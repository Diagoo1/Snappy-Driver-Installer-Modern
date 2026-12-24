#ifndef SDIO_DRIVER_BACKUP_H
#define SDIO_DRIVER_BACKUP_H
#include <QString>
#include <QVector>
#include <QDateTime>
#include "../native/origin_api.h"

// Copies of the installed driver package, made before that driver is replaced.
// Layout: <root>/packages/<key>/... with <key>.json listing every file and its
// SHA-256, and one <root>/records/<id>.json per replaced device driver. Devices
// that use the same package share one copy.
namespace DriverBackup {
struct Record {
    QString id,deviceId,deviceName,hardwareId,matchedId;
    QString previousVersion,previousDate,previousProvider,newVersion;
    QString package;   // key below <root>/packages; empty when Windows itself supplies the driver
    QString inf;       // file name inside the package, or inside the Windows INF folder
    QString state;     // prepared, installed, failed, restored
    QDateTime created;
    qint64 bytes;
    Record():bytes(0){}
};
// Beside the program, or in the user profile when that folder is read only.
QString defaultRoot();
// The driver store that keeps complete packages starts with Windows Vista.
bool supported();
// Folder of the installed third-party package; empty when Windows does not know it.
QString installedPackage(const QString &infName);
// Copies one package folder and returns its key. Reuses an identical verified copy.
QString copyPackage(const QString &source,const QString &root,qint64 *bytes=0);
// Throws a readable error when any file is missing, changed or added.
void verifyPackage(const QString &root,const QString &key);
// Returns a record with an empty id when the device has no driver to keep.
Record create(const sdiomodern::Device&,const sdiomodern::Candidate&,const QString &root);
void save(const Record&,const QString &root);
void setState(const QString &id,const QString &state,const QString &root);
QVector<Record> list(const QString &root);
// Hardware ID that reaches exactly the backed-up device on this computer.
QString restoreTarget(const Record&,const sdiomodern::Snapshot&);
// Verified full path of the INF to install again.
QString restorableInf(const Record&,const QString &root);
void remove(const Record&,const QString &root);
}
#endif
