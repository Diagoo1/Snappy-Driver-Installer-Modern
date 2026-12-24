#include "driver_backup.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QStorageInfo>
#include <QTemporaryFile>
#include <QUuid>
#include <algorithm>
#include <stdexcept>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace DriverBackup {
static void fail(const char *message){throw std::runtime_error(message);}
static QDir packages(const QString &root){return QDir(QDir(root).filePath(QStringLiteral("packages")));}
static QDir records(const QString &root){return QDir(QDir(root).filePath(QStringLiteral("records")));}
static bool safeKey(const QString &key){static const QRegularExpression rule(QStringLiteral("^[0-9a-f]{8,40}$"));return rule.match(key).hasMatch();}
// A plain file name: a record can be edited by hand and must not lead outside its folder.
static bool safeName(const QString &name){static const QRegularExpression rule(QStringLiteral("^[^\\\\/:*?\"<>|]{1,200}\\.inf$"),QRegularExpression::CaseInsensitiveOption);return rule.match(name).hasMatch();}
static bool safeRelative(const QString &path){return !path.isEmpty() && !path.contains(QLatin1Char(':')) && !path.contains(QLatin1Char('\\')) && QDir::isRelativePath(path) && QDir::cleanPath(path)==path && !path.startsWith(QStringLiteral(".."));}
static QByteArray sha256(const QString &file){QFile in(file);QCryptographicHash hash(QCryptographicHash::Sha256);if(!in.open(QIODevice::ReadOnly) || !hash.addData(&in))fail("A driver backup file could not be read.");return hash.result().toHex();}
static void writeJson(const QString &file,const QJsonObject &value){QSaveFile out(file);const QByteArray bytes=QJsonDocument(value).toJson();if(!out.open(QIODevice::WriteOnly) || out.write(bytes)!=bytes.size() || !out.commit())fail("The driver backup record could not be saved.");}
static QJsonObject readJson(const QString &file){QFile in(file);if(!in.open(QIODevice::ReadOnly) || in.size()>8*1024*1024)return QJsonObject();return QJsonDocument::fromJson(in.readAll()).object();}
static QString windowsFolder(){
#ifdef Q_OS_WIN
    wchar_t path[MAX_PATH]={};const UINT size=GetSystemWindowsDirectoryW(path,MAX_PATH);if(size && size<MAX_PATH)return QDir::fromNativeSeparators(QString::fromWCharArray(path));
#endif
    return QString();
}
// Driver-store files, without the caches Windows makes itself.
static QStringList packageFiles(const QString &folder){
    QStringList files;const QDir base(folder);QDirIterator it(folder,QDir::Files|QDir::Hidden|QDir::System,QDirIterator::Subdirectories);
    while(it.hasNext()){const QString path=it.next();if(it.fileInfo().isSymLink())fail("The installed driver package contains an unexpected link.");if(!path.endsWith(QStringLiteral(".pnf"),Qt::CaseInsensitive))files<<base.relativeFilePath(path);}
    std::sort(files.begin(),files.end());return files;
}

QString defaultRoot(){
    const QString beside=QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("driver-backups"));if(QDir(beside).exists())return beside;
    QTemporaryFile probe(QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("write-XXXXXX.tmp")));if(probe.open())return beside;
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)).filePath(QStringLiteral("driver-backups"));
}
bool supported(){
#ifdef Q_OS_WIN
    return QDir(QDir(windowsFolder()).filePath(QStringLiteral("System32/DriverStore/FileRepository"))).exists() ||
        QDir(QDir(windowsFolder()).filePath(QStringLiteral("Sysnative/DriverStore/FileRepository"))).exists();
#else
    return false;
#endif
}
QString installedPackage(const QString &infName){
#ifdef Q_OS_WIN
    const QString name=QFileInfo(QDir::fromNativeSeparators(infName)).fileName();if(!safeName(name))return QString();
    // Present since Vista; looked up at run time so the program still starts on XP.
    typedef BOOL (WINAPI *Locate)(PCWSTR,PVOID,PCWSTR,PWSTR,DWORD,PDWORD);
    const HMODULE setup=GetModuleHandleW(L"setupapi.dll");const Locate locate=setup?reinterpret_cast<Locate>(reinterpret_cast<void*>(GetProcAddress(setup,"SetupGetInfDriverStoreLocationW"))):0;
    if(!locate)return QString();
    wchar_t path[1024]={};DWORD needed=0;if(!locate(reinterpret_cast<PCWSTR>(name.utf16()),0,0,path,1024,&needed))return QString();
    QString inf=QDir::fromNativeSeparators(QString::fromWCharArray(path));
    if(!inf.contains(QStringLiteral("/DriverStore/FileRepository/"),Qt::CaseInsensitive))return QString();
    if(!QFileInfo(inf).isFile()){ // Vista redirects this folder for 32-bit programs.
        QString native=inf;native.replace(QStringLiteral("/System32/"),QStringLiteral("/Sysnative/"),Qt::CaseInsensitive);if(!QFileInfo(native).isFile())return QString();inf=native;
    }
    return inf;
#else
    Q_UNUSED(infName);return QString();
#endif
}
QString copyPackage(const QString &source,const QString &root,qint64 *bytes){
    const QStringList files=packageFiles(source);if(files.isEmpty())fail("The installed driver package is empty.");
    qint64 total=0;QByteArray identity;
    for(const QString &file:files){const QFileInfo info(QDir(source).filePath(file));total+=info.size();identity+=file.toLower().toUtf8()+'|'+QByteArray::number(info.size())+'|';if(info.size()<4*1024*1024 && (file.endsWith(QStringLiteral(".inf"),Qt::CaseInsensitive) || file.endsWith(QStringLiteral(".cat"),Qt::CaseInsensitive)))identity+=sha256(info.filePath());identity+='\n';}
    if(bytes)*bytes=total;
    const QString key=QString::fromLatin1(QCryptographicHash::hash(identity,QCryptographicHash::Sha256).toHex().left(16));const QDir store=packages(root);
    if(!QDir().mkpath(store.path()))fail("The driver backup folder is not writable.");
    if(QFileInfo(store.filePath(key+QStringLiteral(".json"))).isFile()){
        try{verifyPackage(root,key);return key;}catch(const std::exception&){} // damaged copy: make it again
        QFile::remove(store.filePath(key+QStringLiteral(".json")));
    }
    QDir(store.filePath(key)).removeRecursively();
    const QStorageInfo disk(store.path());if(disk.isValid() && disk.bytesAvailable()<total+64*1024*1024)fail("There is not enough free space to back up the current driver.");
    const QDir target(store.filePath(key));QJsonArray list;
    try{
        for(const QString &file:files){
            const QString from=QDir(source).filePath(file),to=target.filePath(file);if(!QDir().mkpath(QFileInfo(to).path()))fail("The driver backup folder is not writable.");
            QFile in(from),out(to);QCryptographicHash hash(QCryptographicHash::Sha256);if(!in.open(QIODevice::ReadOnly))fail("A file of the installed driver could not be read.");if(!out.open(QIODevice::WriteOnly))fail("The driver backup folder is not writable.");
            qint64 size=0;while(!in.atEnd()){const QByteArray block=in.read(1024*1024);if(block.isEmpty())fail("A file of the installed driver could not be read.");hash.addData(block);if(out.write(block)!=block.size())fail("The driver backup could not be written completely.");size+=block.size();}
            if(!out.flush() || out.error()!=QFile::NoError)fail("The driver backup could not be written completely.");out.close();
            QJsonObject item;item.insert(QStringLiteral("path"),file);item.insert(QStringLiteral("size"),static_cast<double>(size));item.insert(QStringLiteral("sha256"),QString::fromLatin1(hash.result().toHex()));list.append(item);
        }
        // Written last: without this list a package is treated as incomplete.
        QJsonObject manifest;manifest.insert(QStringLiteral("schema"),1);manifest.insert(QStringLiteral("files"),list);writeJson(store.filePath(key+QStringLiteral(".json")),manifest);
        verifyPackage(root,key);
    }catch(...){QFile::remove(store.filePath(key+QStringLiteral(".json")));QDir(target.path()).removeRecursively();throw;}
    return key;
}
void verifyPackage(const QString &root,const QString &key){
    if(!safeKey(key))fail("The driver backup record is damaged.");
    const QDir store=packages(root);const QJsonArray list=readJson(store.filePath(key+QStringLiteral(".json"))).value(QStringLiteral("files")).toArray();const QString folder=store.filePath(key);
    if(list.isEmpty())fail("The driver backup is incomplete.");QStringList expected;
    for(const QJsonValue &value:list){const QJsonObject item=value.toObject();const QString path=item.value(QStringLiteral("path")).toString();if(!safeRelative(path))fail("The driver backup record is damaged.");expected<<path;
        const QFileInfo info(QDir(folder).filePath(path));if(!info.isFile() || info.size()!=static_cast<qint64>(item.value(QStringLiteral("size")).toDouble()) || sha256(info.filePath())!=item.value(QStringLiteral("sha256")).toString().toLatin1())fail("The driver backup was changed or is incomplete. It will not be installed.");}
    std::sort(expected.begin(),expected.end());if(packageFiles(folder)!=expected)fail("The driver backup was changed or is incomplete. It will not be installed.");
}
Record create(const sdiomodern::Device &device,const sdiomodern::Candidate &candidate,const QString &root){
    auto text=[](const std::wstring &value){return QString::fromStdWString(value);};
    Record record;const QString installed=QFileInfo(QDir::fromNativeSeparators(text(device.installed.inf))).fileName();
    if(!device.hasInstalledDriver)return record;
    if(!safeName(installed) || device.hardwareIds.empty())fail("The current driver of this device could not be identified for a backup.");
    record.deviceId=text(device.instanceId);record.deviceName=text(device.name);record.hardwareId=text(device.hardwareIds.front());record.matchedId=text(device.installed.hardwareId);
    record.previousVersion=text(device.installed.version);record.previousDate=text(device.installed.date);record.previousProvider=text(device.installed.provider);record.newVersion=text(candidate.version);
    static const QRegularExpression thirdParty(QStringLiteral("^oem\\d+\\.inf$"),QRegularExpression::CaseInsensitiveOption);
    if(thirdParty.match(installed).hasMatch()){
        const QString inf=installedPackage(installed);if(inf.isEmpty())fail("Windows did not provide the files of the current driver.");
        record.package=copyPackage(QFileInfo(inf).path(),root,&record.bytes);record.inf=QFileInfo(inf).fileName();
    }else{
        // Drivers delivered with Windows stay in its INF folder and need no copy.
        if(!QFileInfo(QDir(windowsFolder()).filePath(QStringLiteral("inf/")+installed)).isFile())fail("Windows did not provide the files of the current driver.");
        record.inf=installed;
    }
    record.id=QString::fromLatin1(QUuid::createUuid().toRfc4122().toHex());record.created=QDateTime::currentDateTimeUtc();record.state=QStringLiteral("prepared");save(record,root);return record;
}
void save(const Record &r,const QString &root){
    if(!safeKey(r.id) || !QDir().mkpath(records(root).path()))fail("The driver backup record could not be saved.");
    QJsonObject o;o.insert(QStringLiteral("schema"),1);o.insert(QStringLiteral("id"),r.id);o.insert(QStringLiteral("deviceId"),r.deviceId);o.insert(QStringLiteral("deviceName"),r.deviceName);o.insert(QStringLiteral("hardwareId"),r.hardwareId);o.insert(QStringLiteral("matchedId"),r.matchedId);
    o.insert(QStringLiteral("previousVersion"),r.previousVersion);o.insert(QStringLiteral("previousDate"),r.previousDate);o.insert(QStringLiteral("previousProvider"),r.previousProvider);o.insert(QStringLiteral("newVersion"),r.newVersion);
    o.insert(QStringLiteral("package"),r.package);o.insert(QStringLiteral("inf"),r.inf);o.insert(QStringLiteral("state"),r.state);o.insert(QStringLiteral("created"),r.created.toString(Qt::ISODate));o.insert(QStringLiteral("bytes"),static_cast<double>(r.bytes));
    writeJson(records(root).filePath(r.id+QStringLiteral(".json")),o);
}
QVector<Record> list(const QString &root){
    QVector<Record> result;const QDir folder=records(root);
    for(const QString &file:folder.entryList(QStringList()<<QStringLiteral("*.json"),QDir::Files)){
        const QJsonObject o=readJson(folder.filePath(file));Record r;auto text=[&o](const char *name){return o.value(QLatin1String(name)).toString();};
        r.id=text("id");r.deviceId=text("deviceId");r.deviceName=text("deviceName");r.hardwareId=text("hardwareId");r.matchedId=text("matchedId");r.previousVersion=text("previousVersion");r.previousDate=text("previousDate");r.previousProvider=text("previousProvider");r.newVersion=text("newVersion");r.package=text("package");r.inf=text("inf");r.state=text("state");
        r.created=QDateTime::fromString(text("created"),Qt::ISODate);r.bytes=static_cast<qint64>(o.value(QStringLiteral("bytes")).toDouble());
        if(o.value(QStringLiteral("schema")).toInt()!=1 || !safeKey(r.id) || file!=r.id+QStringLiteral(".json") || !safeName(r.inf) || r.hardwareId.isEmpty() || (!r.package.isEmpty() && !safeKey(r.package)))continue;
        result.append(r);
    }
    std::sort(result.begin(),result.end(),[](const Record &a,const Record &b){return a.created>b.created;});return result;
}
void setState(const QString &id,const QString &state,const QString &root){for(Record r:list(root))if(r.id==id){r.state=state;save(r,root);return;}}
QString restoreTarget(const Record &r,const sdiomodern::Snapshot &snapshot){
    auto has=[](const std::vector<std::wstring> &ids,const QString &wanted){for(const std::wstring &id:ids)if(QString::fromStdWString(id).compare(wanted,Qt::CaseInsensitive)==0)return true;return false;};
    const sdiomodern::Device *device=0;for(const sdiomodern::Device &d:snapshot.devices)if(QString::fromStdWString(d.instanceId).compare(r.deviceId,Qt::CaseInsensitive)==0)device=&d;
    if(!device)fail("The device of this saved driver is not connected. Connect it and scan again.");
    // The ID the old driver matched is preferred; the installer needs one that names a single device.
    for(const QString &id:QStringList()<<r.matchedId<<r.hardwareId){
        if(id.isEmpty() || !has(device->hardwareIds,id))continue;int owners=0;
        for(const sdiomodern::Device &d:snapshot.devices)if(has(d.hardwareIds,id) || has(d.compatibleIds,id))++owners;
        if(owners==1)return id;
    }
    fail("Several identical devices are connected. Use Roll Back Driver in Windows Device Manager for this one.");return QString();
}
QString restorableInf(const Record &r,const QString &root){
    if(!safeName(r.inf))fail("The driver backup record is damaged.");
    QString path;if(r.package.isEmpty())path=QDir(windowsFolder()).filePath(QStringLiteral("inf/")+r.inf);
    else{verifyPackage(root,r.package);path=QDir(packages(root).filePath(r.package)).filePath(r.inf);}
    if(!QFileInfo(path).isFile())fail("The previous driver is no longer available.");return QFileInfo(path).absoluteFilePath();
}
void remove(const Record &r,const QString &root){
    if(!safeKey(r.id) || !QFile::remove(records(root).filePath(r.id+QStringLiteral(".json"))))fail("The driver backup could not be deleted.");
    if(!safeKey(r.package))return;for(const Record &other:list(root))if(other.package==r.package)return;
    QFile::remove(packages(root).filePath(r.package+QStringLiteral(".json")));if(!QDir(packages(root).filePath(r.package)).removeRecursively())fail("The driver backup could not be deleted.");
}
}
