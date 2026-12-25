#include "main_window.h"
#include "accent_picker.h"
#include "motion.h"
#include "opening_page.h"
#include "opening_scene.h"
#include "page_parts.h"
#include "shell_frame.h"
#include "drop_target.h"
#include "ui_scale.h"
#include <QMimeData>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QDesktopWidget>
#include <QStandardItemModel>
#include "ui_language.h"
#include "restart_prompt.h"
#include "driver_restore_dialog.h"
#include "sharing_restore.h"
#include "app_update.h"
#include <QLineEdit>
#include "sidebar.h"
#include "title_bar.h"
#include "tools_drawer.h"
#include "engine_bridge.h"
#include "driver_catalog.h"
#include "driver_workspace.h"
#include "installation_workspace.h"
#include "ui_elements.h"
#include "vector_icons.h"
#include "system_profile.h"
#include "origin_languages.h"
#include "offline_paths.h"
#include "appearance.h"
#include "window_motion.h"
#include "motion_preference.h"
#include <QWindowStateChangeEvent>
#include <QStyle>
#include "support_report.h"
#include "online_dialog.h"
#include "update_policy.h"
#include <QSpinBox>
#include <QDateTimeEdit>
#include <QCheckBox>
#include <QSaveFile>
#include <QSignalBlocker>
#include <QJsonDocument>
#include "theme.h"
#include "theme_preference.h"
#include <QApplication>
#include <QCloseEvent>
#include <QDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QToolButton>
#include <QLabel>
#include <QFrame>
#include <QProgressBar>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QDirIterator>
#include <QStandardPaths>
#include <QUuid>
#include <QDesktopServices>
#include <QStackedWidget>
#include <QComboBox>
#include "searchable_language_combo.h"
#include <QListView>
#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>
#include <QSettings>
#include "app_settings.h"
#include "about_page.h"
#include "portable_library.h"
#include "automation_plan.h"
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QElapsedTimer>
#include "scan_overlay.h"
#include <QDesktopServices>
#include <QProcess>
#include <QMenu>
#include <QCursor>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QSysInfo>
#include <QUrl>
#include <QEvent>
#include <QResizeEvent>
#include <QFont>
#include <QTimer>
#include <QDateTime>
#include <QJsonArray>
#include <QUuid>
#include <QPainter>
#include <QPainterPath>
#include <QStyle>
#include <exception>
#ifdef Q_OS_WIN
#include <windows.h>
#include <windowsx.h>
#endif

static QLabel *newLabel(const QString &text,const char *name,QWidget *parent)
{
    QLabel *v=new QLabel(text,parent);
    v->setObjectName(QString::fromLatin1(name));
    v->setWordWrap(true);
    return v;
}
static QPushButton *newButton(const QString &name,const char *style,QWidget *parent)
{
    QPushButton *b=new ActionButton(name,parent);
    b->setObjectName(QString::fromLatin1(style));
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

MainWindow::MainWindow(bool demo,QWidget *parent)
    : QWidget(parent),m_demo(demo),m_arabic(false),m_dark(false),m_reduceMotion(false),m_closeWhenIdle(false),
      m_currentPage(0),m_settings(0),m_sidebar(0),m_titleBar(0),m_toolsDrawer(0),m_pages(0),
      m_engine(new EngineBridge(this)),m_scanOverlay(0),m_scanClock(new QElapsedTimer),
      m_catalog(new DriverCatalog(this)),
      m_drivers(0),m_installation(0),m_diagnosticsTitle(0),m_diagnosticsSubtitle(0),m_offlineTitle(0),
      m_offlineStatus(0),m_driversFolder(0),m_indexesFolder(0),m_toolsFolder(0),m_settingsTitle(0),
      m_settingsHint(0),m_langLabel(0),m_motionLabel(0),m_langNotice(0),
      m_language(0),m_motionSwitch(0),m_driversBrowse(0),m_indexesBrowse(0),
      m_probeButton(0),m_onlineButton(0),m_probeStatus(0),m_probeHint(0)
{
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setObjectName(QStringLiteral("root"));
    setWindowTitle(QStringLiteral("Snappy Driver Installer"));
    resize(1400,840);
    {const QSize room=QApplication::desktop()->availableGeometry(this).size();setMinimumSize(qMin(950,room.width()),qMin(640,room.height()));}setAcceptDrops(true);
    const QString root=QCoreApplication::applicationDirPath();
    m_driversPath=QDir(root).filePath(QStringLiteral("drivers"));
    m_indexesPath=QDir(root).filePath(QStringLiteral("indexes"));
    m_toolsPath=QDir(root).filePath(QStringLiteral("tools"));
    m_settings=createAppSettings(root,this);
    const QByteArray sessionData=qgetenv("SDIO_LEGACY_SESSION");qunsetenv("SDIO_LEGACY_SESSION");
    const QJsonObject legacySession=sessionData.size()<=65536?QJsonDocument::fromJson(sessionData).object():QJsonObject();
    m_sessionTheme=legacySession.value(QStringLiteral("themeDocument")).toObject();
    m_catalog->setIgnoredHardwareIds(m_settings->value(QStringLiteral("ignoredHardwareIds")).toStringList());
    connect(m_catalog,&DriverCatalog::ignoredChanged,this,[this](const QStringList &ids){m_settings->setValue(QStringLiteral("ignoredHardwareIds"),ids);m_settings->sync();});
    m_languageCode=(legacySession.contains(QStringLiteral("lang"))?legacySession.value(QStringLiteral("lang")).toString():m_settings->value(QStringLiteral("language"),QStringLiteral("english")).toString()).toLower();
    if(m_languageCode==QStringLiteral("en"))m_languageCode=QStringLiteral("english");
    if(m_languageCode==QStringLiteral("ar"))m_languageCode=QStringLiteral("arabic");
    if(m_languageCode==QStringLiteral("hebrew"))m_languageCode=QStringLiteral("english");
    m_arabic=m_languageCode==QStringLiteral("arabic");
    UiLanguage::setLanguage(m_languageCode);
    ThemePreference::upgrade(*m_settings);m_themeMode=ThemePreference::mode(*m_settings);m_dark=ThemePreference::effective(m_themeMode);loadColors();
    // Until the person chooses, motion follows Windows and stays off over Remote Desktop.
    m_reduceMotion=m_settings->value(QStringLiteral("reduceMotion"),MotionPreference::systemReduced()).toBool();
    // Restore motion once for this upgrade; keep subsequent accessibility choices.
    if(m_settings->value(QStringLiteral("motionProfile"),0).toInt()<2){
        m_reduceMotion=MotionPreference::systemReduced();m_settings->remove(QStringLiteral("reduceMotion"));
        m_settings->setValue(QStringLiteral("motionProfile"),2);
    }
    applyMotion();
    const QString siblingDrivers=m_driversPath,siblingIndexes=m_indexesPath;
    const QString savedDrivers=m_settings->value(QStringLiteral("driversPath")).toString();
    const QString savedIndexes=m_settings->value(QStringLiteral("indexesPath")).toString();
    // Running next to an SDIO Offline tree takes precedence over stale settings
    // from previous copies. Never search arbitrary disk locations.
    if(!(QDir(siblingDrivers).exists() && QDir(siblingIndexes).exists())){
        // An empty QDir means the current folder and always exists, so nothing saved must keep the defaults.
        if(!savedDrivers.isEmpty() && QDir(savedDrivers).exists())m_driversPath=savedDrivers;
        if(!savedIndexes.isEmpty() && QDir(savedIndexes).exists())m_indexesPath=savedIndexes;
    }


    if(legacySession.contains(QStringLiteral("drivers")))m_driversPath=legacySession.value(QStringLiteral("drivers")).toString();
    if(legacySession.contains(QStringLiteral("indexes")))m_indexesPath=legacySession.value(QStringLiteral("indexes")).toString();
    QVBoxLayout *mainLayout=new QVBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);
    m_titleBar=new TitleBar(this);
    mainLayout->addWidget(m_titleBar);
    m_root=new QStackedWidget(this);mainLayout->addWidget(m_root,1);
    m_opening=new OpeningPage(m_root);m_frame=new ShellFrame(m_root);
    m_root->addWidget(m_opening);m_root->addWidget(m_frame);m_root->setCurrentWidget(m_frame);
    m_sidebar=new Sidebar(m_frame);m_pages=new QStackedWidget(m_frame);m_pages->setObjectName(QStringLiteral("workspacePages"));
    m_drivers=new DriverWorkspace(m_catalog,m_pages);
    m_drivers->setInstallationPreferences(m_settings->value(QStringLiteral("installation/restorePointRequired"),true).toBool(),m_settings->value(QStringLiteral("installation/rebootAfter"),false).toBool(),m_settings->value(QStringLiteral("installation/backupDrivers"),true).toBool());
    m_installation=new InstallationWorkspace(m_pages);
    m_pages->addWidget(m_drivers);           // 0
    m_pages->addWidget(createDiagnostics()); // 1
    m_pages->addWidget(createOffline());     // 2
    m_pages->addWidget(createSettings());    // 3
    m_pages->addWidget(m_installation);      // 4
    m_pages->addWidget(createAbout());       // 5
    m_frame->setParts(m_sidebar,m_pages);
    // Draw the tools overlay above the workspace (below the titlebar).
    m_scanOverlay=new ScanOverlay(m_pages);
    m_scanOverlay->setGeometry(m_pages->rect());
    m_scanOverlay->hide();
    m_toolsDrawer=new ToolsDrawer(this);
    m_toolsDrawer->setGeometry(0,m_titleBar->height(),width(),height()-m_titleBar->height());
    m_toolsDrawer->setMotionEnabled(!m_reduceMotion);
    connect(m_toolsDrawer,&ToolsDrawer::actionRequested,this,&MainWindow::dispatchTool);
    connect(m_installation,&InstallationWorkspace::driverRestoreRequested,this,&MainWindow::openDriverRestore);
    connect(m_installation,&InstallationWorkspace::systemProtectionRequested,this,[this](){dispatchTool(QStringLiteral("system-protection"));});

    connect(m_sidebar,&Sidebar::pageRequested,this,&MainWindow::navigate);
    connect(m_sidebar,&Sidebar::startRequested,this,[this](){navigate(1);});
    connect(m_titleBar,&TitleBar::appearanceRequested,this,&MainWindow::lookMenu);
    connect(m_catalog,&DriverCatalog::changed,this,&MainWindow::showSummary);
    connect(m_titleBar,&TitleBar::refreshRequested,this,&MainWindow::beginScan);
    connect(m_titleBar,&TitleBar::sidebarRequested,this,&MainWindow::toggleMenu);
    connect(m_titleBar,&TitleBar::menuRequested,this,&MainWindow::openToolsMenu);
    m_windowMotion=new WindowMotion(this);
    connect(m_titleBar,&TitleBar::minimizeRequested,this,[this](){m_windowMotion->minimize();});
    connect(m_titleBar,&TitleBar::closeRequested,this,&MainWindow::close);
    connect(m_titleBar,&TitleBar::maximizeRequested,this,[this](){
        m_windowMotion->toggleMaximized();
    });
    connect(m_engine,&EngineBridge::inventoryReady,this,&MainWindow::onInventoryReady);
    connect(m_engine,&EngineBridge::nativeSnapshotReady,this,&MainWindow::onNativeSnapshot);
    connect(m_engine,&EngineBridge::nativeProgress,this,&MainWindow::onNativeProgress);
    connect(m_engine,&EngineBridge::nativeInstallationFinished,this,&MainWindow::onNativeFinished);
    connect(m_engine,&EngineBridge::engineError,this,&MainWindow::onEngineError);
    connect(m_installation,&InstallationWorkspace::stopRequested,m_engine,&EngineBridge::requestStopAfterCurrent);
    connect(m_engine,&EngineBridge::snapshotSaved,this,[this](const QString &file){
        m_scanOverlay->finish();m_titleBar->setRefreshEnabled(true);m_drivers->setBusy(false);m_probeButton->setEnabled(true);
        setProbeStatus(QStringLiteral("Original SDIO snapshot saved: ")+file);
        if(m_closeWhenIdle)QTimer::singleShot(0,this,SLOT(close()));
    });
    connect(m_engine,&EngineBridge::toolFinished,this,[this](const QString &message){
        m_scanOverlay->finish();
        m_titleBar->setRefreshEnabled(true);m_drivers->setBusy(false);m_probeButton->setEnabled(true);
        m_drivers->setStatus(message);setProbeStatus(message);
        if(!m_pendingInf.isEmpty()){
            const QString wanted=m_pendingInf;m_pendingInf.clear();QDirIterator files(message,QStringList()<<QStringLiteral("*.inf"),QDir::Files,QDirIterator::Subdirectories);QString path;
            while(files.hasNext()){const QString found=files.next();if(QFileInfo(found).fileName().compare(wanted,Qt::CaseInsensitive)==0){path=found;break;}}
            if(path.isEmpty())projectMessage(this,t("INF file not found","لم يُعثر على ملف INF"),message);
            else if(m_locatePendingInf)QProcess::startDetached(QStringLiteral("explorer.exe"),QStringList()<<(QStringLiteral("/select,")+QDir::toNativeSeparators(path)));
            else QProcess::startDetached(QStringLiteral("notepad.exe"),QStringList()<<path);
            return;
        }
        if(m_closeWhenIdle)QTimer::singleShot(0,this,SLOT(close()));
        else projectMessage(this,t("Operation completed","اكتملت العملية"),message);
    });
    connect(m_drivers,&DriverWorkspace::scanRequested,this,&MainWindow::beginScan);
    connect(m_drivers,&DriverWorkspace::installationRequested,this,&MainWindow::beginInstallation);
    connect(m_drivers,&DriverWorkspace::snapshotRequested,this,&MainWindow::openSnapshot);
    connect(m_drivers,&DriverWorkspace::extractRequested,this,&MainWindow::openExtract);
    connect(m_drivers,&DriverWorkspace::packageUpdatesRequested,this,[this](){openOnlinePackages();});connect(m_drivers,&DriverWorkspace::packageUpdateCheckRequested,this,[this](){checkLibraryUpdates();});
    connect(m_drivers,&DriverWorkspace::packageDownloadRequested,this,[this](const QString &package){openOnlinePackages(package);});
    connect(m_drivers,&DriverWorkspace::candidateExtractionRequested,this,[this](int row,int candidate){
        if(m_engine->isBusy() || !m_catalog->native() || row<0 || row>=m_catalog->size())return;
        const DriverEntry &entry=m_catalog->entryRef(row);
        if(candidate<=0 || candidate>=entry.candidates.size() || !entry.candidates[candidate].valid || !entry.candidates[candidate].local)return;
        sdiomodern::InstallPlan plan;plan.generation=m_catalog->nativeSnapshot().generation;plan.confirmed=true;plan.createRestorePoint=false;plan.allowAlternatives=true;
        sdiomodern::Selection selection;selection.deviceInstanceId=entry.device.instanceId.toStdWString();selection.candidateToken=entry.candidates[candidate].engineToken;plan.selections.push_back(selection);
        const QString folder=QFileDialog::getExistingDirectory(this,t("Extract driver files","استخراج ملفات التعريف"));if(folder.isEmpty())return;
        m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);
        m_scanOverlay->startOperation(t("Extracting driver files","استخراج ملفات التعريفات"),entry.device.name,m_reduceMotion);
        m_engine->requestExtraction(plan,folder);
    });
    connect(m_drivers,&DriverWorkspace::optionsRequested,this,&MainWindow::openOptions);
    connect(m_drivers,&DriverWorkspace::infViewRequested,this,[this](int row,int candidate,bool locate){
        if(m_engine->isBusy() || row<0 || row>=m_catalog->size())return;const DriverEntry entry=m_catalog->entry(row);if(candidate<0 || candidate>=entry.candidates.size())return;
        const DriverCandidate data=entry.candidates[candidate];if(data.inf.isEmpty())return;
        if(candidate==0){
            const QString infRoot=QDir(qEnvironmentVariableIsSet("SystemRoot")?QString::fromLocal8Bit(qgetenv("SystemRoot")):QStringLiteral("C:/Windows")).filePath(QStringLiteral("INF"));
            const QString filename=QFileInfo(QDir::fromNativeSeparators(data.inf)).fileName();const QString path=QDir(infRoot).filePath(filename);
            if(!filename.endsWith(QStringLiteral(".inf"),Qt::CaseInsensitive) || !QFileInfo(path).isFile())return;
            if(locate)QProcess::startDetached(QStringLiteral("explorer.exe"),QStringList()<<(QStringLiteral("/select,")+QDir::toNativeSeparators(path)));else QProcess::startDetached(QStringLiteral("notepad.exe"),QStringList()<<path);return;
        }
        if(!data.valid || !data.local || !m_catalog->nativeSnapshot().generation)return;
        sdiomodern::InstallPlan plan;plan.generation=m_catalog->nativeSnapshot().generation;plan.confirmed=true;plan.allowAlternatives=true;plan.createRestorePoint=false;
        sdiomodern::Selection selection;selection.deviceInstanceId=entry.device.instanceId.toStdWString();selection.candidateToken=data.engineToken;plan.selections.push_back(selection);
        const QString folder=QDir(QStandardPaths::writableLocation(QStandardPaths::TempLocation)).filePath(QStringLiteral("SDIO-view-")+QUuid::createUuid().toString());if(!QDir().mkpath(folder))return;
        m_pendingInf=QFileInfo(QDir::fromNativeSeparators(data.inf)).fileName();m_locatePendingInf=locate;m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);
        m_scanOverlay->startOperation(t("Preparing driver details","تجهيز بيانات التعريف"),t("Extracting the INF for viewing. No driver will be installed.","استخراج INF للعرض فقط، دون تثبيت أي تعريف."),m_reduceMotion);m_engine->requestExtraction(plan,folder);
    });
    connect(m_installation,&InstallationWorkspace::backRequested,this,[this](){navigate(0);if(m_lastInstallation.restoreFailed)QTimer::singleShot(0,m_drivers,&DriverWorkspace::openInstallOptions);});
    connect(m_installation,&InstallationWorkspace::simulationFinished,this,[this](bool reboot){
        if(!reboot) return;
        projectMessage(this,t("Reboot required — preview","مطلوب إعادة تشغيل — معاينة"),
            t("This is a demonstration. No reboot or driver installation will occur.","هذه محاكاة فقط، ولن يحدث تثبيت تعريفات أو إعادة تشغيل."),false,m_arabic);
    });
    connect(m_installation,&InstallationWorkspace::activeChanged,this,[this](bool active){
        m_titleBar->setStatus(active?(m_demo?QStringLiteral("DEMO - NO CHANGES"):
            QStringLiteral("NATIVE INSTALLATION - DO NOT INTERRUPT")):
            (m_demo?QStringLiteral("DEMO - READ ONLY"):QStringLiteral("ORIGIN NATIVE CORE")));
    });
    connect(m_driversBrowse,&QPushButton::clicked,this,&MainWindow::chooseDriversFolder);
    connect(m_indexesBrowse,&QPushButton::clicked,this,&MainWindow::chooseIndexesFolder);
    connect(m_probeButton,&QPushButton::clicked,this,&MainWindow::beginScan);
    m_language->setProperty("languageSelector",true);
    connect(m_language,SIGNAL(currentIndexChanged(int)),this,SLOT(updateLanguage(int)));
    connect(m_motionSwitch,&ToggleSwitch::toggled,this,&MainWindow::updateReduceMotion);

    m_language->blockSignals(true);
    const int localeIndex=m_language->findData(m_languageCode);
    m_language->setCurrentIndex(localeIndex<0?0:localeIndex);
    m_language->blockSignals(false);
    m_motionSwitch->blockSignals(true);m_motionSwitch->setChecked(m_reduceMotion);m_motionSwitch->blockSignals(false);
    m_motionSwitch->setPosition(m_reduceMotion?1.0:0.0);
    m_motionSwitch->setMotionEnabled(!m_reduceMotion);
    m_drivers->setDemo(m_demo);
    if(!legacySession.isEmpty()){
        sdiomodern::Paths options;options.drivers=m_driversPath.toStdWString();options.indexes=m_indexesPath.toStdWString();options.logDirectory=QDir(root).filePath(QStringLiteral("logs")).toStdWString();options.targetVersion=legacySession.value(QStringLiteral("targetVersion")).toInt();options.targetArchitecture=legacySession.value(QStringLiteral("targetArchitecture")).toInt();options.disableInstall=legacySession.value(QStringLiteral("disableInstall")).toBool();options.filterServicePacks=legacySession.value(QStringLiteral("filterServicePacks")).toBool();options.failSafe=legacySession.value(QStringLiteral("failSafe")).toBool();options.deleteExtraInf=legacySession.value(QStringLiteral("deleteExtraInf")).toBool();options.dpInst=legacySession.value(QStringLiteral("dpInst")).toBool();options.keepTempFiles=legacySession.value(QStringLiteral("keepTempFiles")).toBool();options.keepUnpackedIndex=legacySession.value(QStringLiteral("keepUnpackedIndex")).toBool();options.noLog=legacySession.value(QStringLiteral("noLog")).toBool();m_engine->setSessionOptions(options);
        {QSignalBlocker v(m_targetVersion),a(m_targetArchitecture);m_targetVersion->setCurrentIndex(qMax(0,m_targetVersion->findData(options.targetVersion)));m_targetArchitecture->setCurrentIndex(qMax(0,m_targetArchitecture->findData(options.targetArchitecture)));}
        m_drivers->applyLegacyDisplay(legacySession.value(QStringLiteral("filters")).toInt(-1),legacySession.value(QStringLiteral("expertmode")).toBool(),legacySession.value(QStringLiteral("showdrpnames1")).toBool() || legacySession.value(QStringLiteral("showdrpnames2")).toBool());
        if(legacySession.value(QStringLiteral("wndwx")).toInt()>0 && legacySession.value(QStringLiteral("wndwy")).toInt()>0){resize(qMax(950,legacySession.value(QStringLiteral("wndwx")).toInt()),qMax(640,legacySession.value(QStringLiteral("wndwy")).toInt()));setProperty("legacyWindowSize",true);}
    }
    m_installation->setAvailability(m_engine->canInstall(),m_demo);
    m_drivers->setAnimations(!m_reduceMotion);
    applyTheme();
    translateUi();
    updateDiagnostics();
    updateOffline();refreshLibraryNotice();
    if(!m_demo && m_settings->value(QStringLiteral("transfer/keepSharing"),true).toBool()){
        OnlinePackages::setSharingEnabled(true);OnlinePackages::TransferSettings limits;limits.keepSharing=true;limits.uploadKiB=m_settings->value(QStringLiteral("transfer/uploadKiB"),64).toInt();limits.connections=m_settings->value(QStringLiteral("transfer/connections"),40).toInt();limits.port=m_settings->value(QStringLiteral("transfer/port"),0).toInt();
        m_sharingRestore=new SharingRestore(QDir(m_driversPath).filePath(QStringLiteral(".sdio-downloads")),limits,this);m_sharingRestore->start();
    }
    m_updateCheck=new OnlineWorker(this);connect(m_updateCheck,&QThread::finished,this,[this](){
        const QUrl wanted=OnlinePackages::officialMetadataUrl(updateLibraryFamily());
        if(m_updateCheck->metadataUrl!=wanted || m_updateCheck->drivers!=m_driversPath){refreshLibraryNotice();QTimer::singleShot(0,this,[this](){evaluateLibrarySchedule();});return;}
        m_updateError=m_updateCheck->error;if(m_updateError.isEmpty()){m_updateCatalog=m_updateCheck->catalog;m_updateCatalogSource=wanted;UpdatePolicy::succeeded(*m_settings,updateLibraryFamily(),QDateTime::currentDateTimeUtc());}refreshLibraryNotice();
    });
    if(!m_demo){m_settings->setValue(QStringLiteral("updates/launchesSinceCheck"),qMin(1000,m_settings->value(QStringLiteral("updates/launchesSinceCheck"),0).toInt()+1));m_settings->sync();QTimer::singleShot(1800,this,[this](){evaluateLibrarySchedule(true);});QTimer *schedule=new QTimer(this);schedule->setInterval(60000);connect(schedule,&QTimer::timeout,this,[this](){evaluateLibrarySchedule();});schedule->start();}
    fitMenu(false);
#ifdef Q_OS_WIN
    prepareNativeWindow();
#endif
}
MainWindow::~MainWindow() {if(m_updateCheck){m_updateCheck->stop.store(true);if(m_updateCheck->isRunning()){m_updateCheck->disconnect(this);m_updateCheck->setParent(0);connect(m_updateCheck,&QThread::finished,m_updateCheck,&QObject::deleteLater);}}OnlinePackages::stopSharing();delete m_sharingRestore;delete m_scanClock;}
void MainWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if(m_toolsDrawer && m_titleBar)
        m_toolsDrawer->setGeometry(0,m_titleBar->height(),width(),qMax(0,height()-m_titleBar->height()));
    if(m_scanOverlay)m_scanOverlay->setGeometry(m_pages->rect());
    fitMenu(false);
}
// The menu shows only its icons in a narrow window, or where the person prefers it that way.
void MainWindow::fitMenu(bool animated)
{
    if(!m_frame)return;
    m_narrow=width()<1100;
    const bool small=m_narrow || m_settings->value(QStringLiteral("ui/compactMenu"),false).toBool();
    if(m_sidebar->isCollapsed()!=small && (animated || m_narrow!=m_wasNarrow || !isVisible()))m_frame->setCollapsed(small,animated);
    m_wasNarrow=m_narrow;
}
void MainWindow::toggleMenu()
{
    const bool collapse=!m_sidebar->isCollapsed();
    if(!m_narrow){
        m_settings->setValue(QStringLiteral("ui/compactMenu"),collapse);
        QSignalBlocker quiet(m_compactMenu);m_compactMenu->setChecked(collapse);
    }
    m_frame->setCollapsed(collapse,true);
}
void MainWindow::changeEvent(QEvent *e)
{
    QWidget::changeEvent(e);
    if(e->type()==QEvent::ActivationChange && isActiveWindow() && m_look)QTimer::singleShot(0,this,[this](){refreshSystemTheme();});
    if(e->type()==QEvent::WindowStateChange && m_titleBar){
        const bool restored=static_cast<QWindowStateChangeEvent*>(e)->oldState().testFlag(Qt::WindowMinimized) && !isMinimized();
        m_titleBar->setMaximized(isMaximized());setProperty("maximized",isMaximized());
        if(restored && m_windowMotion)m_windowMotion->restoredFromMinimized();
    }
}
#ifdef Q_OS_WIN
void MainWindow::prepareNativeWindow()
{
    // Windows keeps its own resizing, snapping and minimizing; the program draws the whole face.
    HWND window=reinterpret_cast<HWND>(winId());
    SetWindowLongW(window,GWL_STYLE,(GetWindowLongW(window,GWL_STYLE)&~WS_CAPTION)|WS_THICKFRAME|WS_MINIMIZEBOX|WS_MAXIMIZEBOX|WS_SYSMENU);
    SetWindowPos(window,0,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
    if(HMODULE dwm=LoadLibraryW(L"dwmapi.dll")){
        typedef HRESULT(WINAPI *SetAttribute)(HWND,DWORD,LPCVOID,DWORD);
        if(SetAttribute set=reinterpret_cast<SetAttribute>(GetProcAddress(dwm,"DwmSetWindowAttribute"))){
            const int rounded=2;set(window,33,&rounded,sizeof(rounded));
            const DWORD noBorder=0xfffffffe;set(window,34,&noBorder,sizeof(noBorder));
        }
        FreeLibrary(dwm);
    }
}
bool MainWindow::nativeEvent(const QByteArray &eventType,void *message,long *result)
{
    const MSG *event=static_cast<MSG*>(message);
    if(eventType!=QByteArray("windows_generic_MSG") || !event)return QWidget::nativeEvent(eventType,message,result);
    if(event->message==WM_NCCALCSIZE){*result=0;return true;}
    // Activation or restoring must never repaint a native frame over the title bar.
    if(event->message==WM_NCACTIVATE || event->message==WM_NCPAINT){*result=event->message==WM_NCACTIVATE?TRUE:0;return true;}
    if(event->message==WM_NCHITTEST && !isMaximized() && !isFullScreen()){
        RECT frame={};GetWindowRect(reinterpret_cast<HWND>(winId()),&frame);
        const int x=GET_X_LPARAM(event->lParam),y=GET_Y_LPARAM(event->lParam);
        const bool left=x<frame.left+7,right=x>=frame.right-7,top=y<frame.top+7,bottom=y>=frame.bottom-7;
        if(top && (left || right)){*result=left?HTTOPLEFT:HTTOPRIGHT;return true;}
        if(bottom && (left || right)){*result=left?HTBOTTOMLEFT:HTBOTTOMRIGHT;return true;}
        if(left || right || top || bottom){*result=left?HTLEFT:right?HTRIGHT:top?HTTOP:HTBOTTOM;return true;}
    }
    if(event->message==WM_GETMINMAXINFO){
        MONITORINFO monitor={};monitor.cbSize=sizeof(monitor);
        if(GetMonitorInfoW(MonitorFromWindow(reinterpret_cast<HWND>(winId()),MONITOR_DEFAULTTONEAREST),&monitor)){
            MINMAXINFO *info=reinterpret_cast<MINMAXINFO*>(event->lParam);
            info->ptMaxPosition.x=monitor.rcWork.left-monitor.rcMonitor.left;info->ptMaxPosition.y=monitor.rcWork.top-monitor.rcMonitor.top;
            info->ptMaxSize.x=monitor.rcWork.right-monitor.rcWork.left;info->ptMaxSize.y=monitor.rcWork.bottom-monitor.rcWork.top;
            RECT client={};GetClientRect(reinterpret_cast<HWND>(winId()),&client);
            const double scale=width()>0 && client.right>0?double(client.right)/width():1.0;
            info->ptMinTrackSize.x=int(minimumWidth()*scale);info->ptMinTrackSize.y=int(minimumHeight()*scale);
            *result=0;return true;
        }
    }
    if((event->message==WM_SETTINGCHANGE || event->message==WM_THEMECHANGED) && m_themeMode==QStringLiteral("system"))
        QTimer::singleShot(50,this,[this](){refreshSystemTheme();});
    if(event->message==WM_POWERBROADCAST)QTimer::singleShot(0,this,[this](){applyMotion();});
    return QWidget::nativeEvent(eventType,message,result);
}
#endif
void MainWindow::dragEnterEvent(QDragEnterEvent *event){
    if(m_engine->isBusy() || m_installation->isActive() || m_scanOverlay->isActive())return;
    const DropTarget::Kind kind=DropTarget::classify(event->mimeData()->urls());
    if(kind==DropTarget::DriverFolder || (kind==DropTarget::SnapshotFile && !m_demo && m_engine->hasSdioMatcher()))event->acceptProposedAction();
}
void MainWindow::dropEvent(QDropEvent *event){
    if(m_engine->isBusy() || m_installation->isActive() || m_scanOverlay->isActive())return;
    QString path;const DropTarget::Kind kind=DropTarget::classify(event->mimeData()->urls(),&path);
    if(kind==DropTarget::DriverFolder){m_catalog->invalidateNative();m_driversPath=path;m_settings->setValue(QStringLiteral("driversPath"),path);m_settings->sync();updateOffline();event->acceptProposedAction();if(!m_demo)beginScan();}
    else if(kind==DropTarget::SnapshotFile && !m_demo && m_engine->hasSdioMatcher()){event->acceptProposedAction();loadSnapshotFile(path);}
}
void MainWindow::closeEvent(QCloseEvent *event)
{
    if(m_demo){if(m_installation->isActive())m_installation->stopDemo();event->accept();return;}
    if(!m_engine->isBusy() && !m_installation->isActive()){event->accept();return;}
    // Never terminate a native Windows driver operation or its worker thread.
    event->ignore();
    if(projectMessage(this,t("Stop after the current operation and close?","التوقف بعد العملية الحالية وإغلاق البرنامج؟"),
        t("The active Windows operation must finish safely. Continue to cancel the remaining queue and close when the current operation finishes. Cancel keeps the application open.",
          "يلزم إنهاء عملية ويندوز الحالية بأمان. متابعة تلغي باقي قائمة الانتظار وتغلق البرنامج بعد إنهاء العملية الحالية. إلغاء يبقي البرنامج مفتوحًا."),true,m_arabic)){
        m_closeWhenIdle=true;m_engine->requestStopAfterCurrent();
    }
}
QString MainWindow::t(const char *en,const char *ar) const
{return UiLanguage::text(QString::fromUtf8(en),QString::fromUtf8(ar));}
QLabel *MainWindow::translatedLabel(const char *en,const char *ar,const char *role,QWidget *parent){QLabel *label=newLabel(t(en,ar),role,parent);label->setProperty("englishCopy",QString::fromUtf8(en));label->setProperty("arabicCopy",QString::fromUtf8(ar));return label;}
QPushButton *MainWindow::translatedButton(const char *en,const char *ar,const char *role,QWidget *parent){QPushButton *button=newButton(t(en,ar),role,parent);button->setProperty("englishCopy",QString::fromUtf8(en));button->setProperty("arabicCopy",QString::fromUtf8(ar));return button;}
QWidget *MainWindow::newPage(){QWidget *p=new QWidget(m_pages);p->setObjectName(QStringLiteral("page"));return p;}
void MainWindow::beginScan()
{
    if(m_engine->isBusy() || m_installation->isActive())return;
    if(!m_demo && !m_engine->hasSdioMatcher()){
        onEngineError(QStringLiteral("This UI-only build has no linked Origin core. Build the native integration target; no demonstration data will be substituted."));return;
    }
    if(!m_demo && (!QDir(m_driversPath).exists() || !QDir(m_indexesPath).exists())){
        navigate(2);setProbeStatus(QStringLiteral("Choose existing drivers and indexes folders, then click Scan with native Origin. No driver archives are bundled with the application."));finishOpening();return;
    }
    if(!m_demo)m_catalog->invalidateNative();
    m_engine->configure(m_driversPath,m_indexesPath,QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("logs")));
    m_scanClock->restart();
    if(!m_openingActive)m_scanOverlay->start(m_arabic?QString::fromUtf8("جارٍ فحص الأجهزة والتعريفات..."):
        QStringLiteral("Scanning devices and offline driver indexes..."),m_reduceMotion);
    m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);
    m_drivers->setStatus(m_demo?QStringLiteral("Preparing explicit demo fixtures..."):
                        QStringLiteral("Native Origin: reading devices, indexes and actual driver matches..."));
    m_engine->requestInventory(m_demo);
}
void MainWindow::onInventoryReady(const QVector<DeviceInfo> &devices,const QString &status)
{
    m_catalog->replace(devices,m_demo);
    if(m_scanOverlay)m_scanOverlay->finish();
    m_drivers->setBusy(false);
    m_titleBar->setRefreshEnabled(true);
    m_probeButton->setEnabled(true);
    m_drivers->setStatus(m_demo?t("DEMO only · Candidate scores and versions are illustrative; no driver changes.",
       "معاينة فقط · الإصدارات والدرجات توضيحية ولا يتم تغيير أي تعريف."):
       t("Windows PnP inventory only · SDIO matching/installation is not connected.",
         "عرض أجهزة ويندوز فقط · لم يتم ربط محرك المطابقة والتثبيت بعد."));
    Q_UNUSED(status);
    QTimer::singleShot(m_openingActive?2300:250,this,[this](){if(!m_engine->isBusy())updateDiagnostics();});
    finishOpening();
}
void MainWindow::navigate(int index)
{
    if(m_scanOverlay && m_scanOverlay->isActive())return;
    if(m_installation->isActive() && index!=4)return;
    if(index==4 && !m_demo && !m_engine->canInstall())index=0;
    if(index<0 || index>=m_pages->count() || index==m_currentPage) return;
    Curtain *before=m_openingActive || !isVisible()?0:m_frame->cover();
    m_currentPage=index;
    m_pages->setCurrentIndex(index);
    m_frame->setMenuShown(index!=4);
    m_sidebar->setCurrentPage(index);
    m_titleBar->setWorkflowLocked(index==4);
    if(m_toolsDrawer && m_toolsDrawer->isOpened())m_toolsDrawer->closeDrawer();
    if(before)before->reveal(m_pages,16);
}
// ---- The opening scene and the way from it to the pages ----
void MainWindow::startOpening()
{
    m_openingActive=true;m_openingEnding=false;m_openingClock.start();
    m_opening->restyle(m_dark);
    m_opening->say(t("Getting to know your computer","جارٍ التعرّف على جهازك"),t("Reading Windows devices…","جارٍ قراءة أجهزة ويندوز…"));
    m_root->setCurrentWidget(m_opening);m_titleBar->setOpening(true);
}
void MainWindow::finishOpening()
{
    if(!m_openingActive || m_openingEnding)return;
    m_openingEnding=true;
    if(!Motion::allowed() || !isVisible() || isMinimized()){enterWorkspace();return;}
    // On a fast computer the scene is still seen and not only a flash.
    QTimer::singleShot(qMax(0,900-int(m_openingClock.elapsed())),this,[this](){
        const int ready=m_drivers->recommendedDrivers();
        if(!m_openingMessage.isEmpty())m_opening->say(t("We couldn't read this library","تعذّرت قراءة المكتبة"),UiLanguage::text(m_openingMessage));
        else if(!m_catalog->size())m_opening->say(t("Choose your driver library","اختر مكتبة التعريفات"),QString());
        else m_opening->say(ready?t("Ready to install: %1","جاهز للتثبيت: %1").arg(ready):t("No newer matches in this library","لا توجد مطابقات أحدث في هذه المكتبة"),QString());
        m_opening->showFinds(m_drivers->deviceFamilies());
        m_opening->art()->finish(true);
        QTimer::singleShot(850,this,[this](){enterWorkspace();});
    });
}
void MainWindow::enterWorkspace()
{
    if(!m_openingActive)return;
    OpeningMove *move=isVisible() && !isMinimized() && Motion::allowed()?OpeningMove::over(this,m_opening->stage(),m_opening->art(),m_opening->nameLabel()):0;
    m_openingActive=false;m_openingEnding=false;
    m_root->setCurrentWidget(m_frame);m_titleBar->setOpening(false);
    auto after=[this](){
        const QString message=m_openingMessage;m_openingMessage.clear();
        if(!message.isEmpty() && !m_closeWhenIdle)QTimer::singleShot(400,this,[this,message](){projectMessage(this,t("Native engine stopped","توقف محرك التعريفات"),UiLanguage::text(message));});
    };
    if(!move){after();return;}
    m_titleBar->layout()->activate();move->done=after;
    move->reveal(QRect(m_pages->mapTo(this,QPoint()),m_pages->size()),m_titleBar->emblemPlace(),m_titleBar->namePlace());
}
// How many devices have a match, beside the menu, and the computer below it.
void MainWindow::showSummary()
{
    if(!m_drivers)return;
    const int ready=m_drivers->recommendedDrivers();const QString model=m_diagnosticFacts.value(QStringLiteral("model"));
    m_sidebar->setCount(0,ready);
    m_sidebar->setDevice(model.isEmpty() || model==QStringLiteral("—")?t("This computer","هذا الكمبيوتر"):model,
        ready?t("Ready to install: %1","جاهز للتثبيت: %1").arg(ready):m_catalog->size()?t("No newer matches in this library","لا توجد مطابقات أحدث في هذه المكتبة"):t("System diagnostics","تشخيص النظام"));
}
void MainWindow::beginInstallation()
{
    if(m_engine->isBusy() || m_installation->isActive() || !m_catalog->selectedDrivers())return;
    const QStringList selected=m_drivers->selectedNames();if(selected.isEmpty())return;
    if(m_demo){navigate(4);m_installation->beginDemo(selected,m_drivers->createRestorePoint(),m_drivers->rebootAfter());return;}
    if(!m_engine->canInstall()){onEngineError(QStringLiteral("This build supports matching only. Experimental native installation was not enabled during the build."));return;}
    sdiomodern::InstallPlan plan=m_catalog->buildPlan(m_drivers->createRestorePoint());
    bool alternative=false;
    const sdiomodern::Snapshot &snap=m_catalog->nativeSnapshot();
    for(std::size_t i=0;i<plan.selections.size();++i)
        for(std::size_t j=0;j<snap.devices.size();++j)
            for(std::size_t k=0;k<snap.devices[j].candidates.size();++k){
                const sdiomodern::Candidate &c=snap.devices[j].candidates[k];
                if(c.token==plan.selections[i].candidateToken && !c.recommended)alternative=true;
            }
    const bool elevated=UiScale::administrator();
    if(onNetworkShare(QCoreApplication::applicationDirPath()) || onNetworkShare(m_driversPath)){
        bool network=false;for(const DriverEntry &entry:m_catalog->entries())
            if(entry.checked && VectorIcons::deviceCategory(entry.device.classKey(),entry.device.name)==QStringLiteral("Network"))network=true;
        if(network && !projectMessage(this,t("Network driver on a shared folder","تعريف شبكة من مجلد مشترك"),
            t("The application or its drivers are on a network folder, and a network driver is selected. Installing it can cut the connection and stop the installation. Copy them to this computer first. Continue anyway?",
              "البرنامج أو التعريفات على مجلد شبكة، وتم تحديد تعريف شبكة. تثبيته قد يقطع الاتصال ويوقف التثبيت. الأفضل نسخها إلى هذا الجهاز أولًا. هل تريد المتابعة رغم ذلك؟"),true,m_arabic))return;
    }
    const bool backup=m_drivers->backupDrivers() && DriverBackup::supported();
    if(!confirmDriverInstallation(this,selected,plan.createRestorePoint,alternative,m_drivers->rebootAfter(),elevated,m_arabic,m_catalog->selectedReinstalls()>0,backup))return;
    if(!elevated){
        m_settings->setValue(QStringLiteral("pendingSelection/items"),QJsonDocument(m_catalog->selectionState()).toJson(QJsonDocument::Compact));
        m_settings->setValue(QStringLiteral("pendingSelection/savedUtc"),QDateTime::currentDateTimeUtc());
        saveSettings();const QString error=UiScale::restartElevated();
        if(error.isEmpty()){QCoreApplication::quit();return;}
        m_settings->remove(QStringLiteral("pendingSelection"));m_settings->sync();
        projectMessage(this,t("Administrator access","صلاحيات المسؤول"),t("The administrator restart was cancelled or could not start. Your selection is unchanged. Windows error: %1","تم إلغاء إعادة الفتح كمسؤول أو تعذّر بدؤها. لم يتغير تحديدك. خطأ ويندوز: %1").arg(error),false,m_arabic);return;
    }
    plan.confirmed=true;plan.allowAlternatives=alternative;
    try{sdiomodern::validatePlan(snap,plan);}catch(const std::exception &e){onEngineError(QString::fromLocal8Bit(e.what()));return;}
    QStringList ids;for(std::size_t i=0;i<plan.selections.size();++i)ids<<QString::fromStdWString(plan.selections[i].deviceInstanceId);
    navigate(4);m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);
    m_installation->beginNative(selected,ids,plan.createRestorePoint);
    if(!m_engine->requestInstallation(plan,backup?DriverBackup::defaultRoot():QString()))m_installation->failNative(QStringLiteral("Native installation could not start."));
}
void MainWindow::openDriverRestore()
{
    if(m_demo || !m_engine->canInstall() || m_installation->isActive())return;
    if(m_engine->isBusy()){projectMessage(this,t("Restore a previous driver","استرجاع تعريف سابق"),t("Wait for the current scan to finish, then try again.","انتظر انتهاء الفحص الحالي ثم حاول مرة أخرى."),false,m_arabic);return;}
    const QString title=t("Restore a previous driver","استرجاع تعريف سابق"),root=DriverBackup::defaultRoot();const bool elevated=UiScale::administrator();
    DriverBackup::Record record;if(!chooseDriverRestore(this,root,elevated,&record))return;
    if(!elevated){
        saveSettings();const QString error=UiScale::restartElevated();if(error.isEmpty()){QCoreApplication::quit();return;}
        projectMessage(this,t("Administrator access","صلاحيات المسؤول"),t("The administrator restart was cancelled or could not start. Your selection is unchanged. Windows error: %1","تم إلغاء إعادة الفتح كمسؤول أو تعذّر بدؤها. لم يتغير تحديدك. خطأ ويندوز: %1").arg(error),false,m_arabic);return;
    }
    if(!m_catalog->native() || !m_catalog->nativeInstallEnabled()){projectMessage(this,title,t("Scan this computer first, then restore the driver.","افحص هذا الكمبيوتر أولًا، ثم استرجع التعريف."),false,m_arabic);return;}
    try{record.hardwareId=DriverBackup::restoreTarget(record,m_catalog->nativeSnapshot());}catch(const std::exception &e){projectMessage(this,title,UiLanguage::text(QString::fromUtf8(e.what())),false,m_arabic);return;}
    navigate(4);m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);
    m_installation->beginNative(QStringList()<<record.deviceName+QStringLiteral(" · ")+record.previousVersion,QStringList()<<record.hardwareId,false);
    if(!m_engine->requestDriverRestore(record,root))m_installation->failNative(QStringLiteral("Native installation could not start."));
}
void MainWindow::openSnapshot()
{
    if(m_demo || !m_catalog->native() || m_engine->isBusy()){
        projectMessage(this,QStringLiteral("Save native snapshot"),QStringLiteral("Complete a native Origin scan first."));return;
    }
    const QString f=QFileDialog::getSaveFileName(this,QStringLiteral("Save original SDIO snapshot"),QStringLiteral("machine.snp"),QStringLiteral("SDIO snapshot (*.snp)"));
    if(f.isEmpty())return;
    m_scanOverlay->startOperation(t("Saving snapshot","حفظ لقطة الجهاز"),t("Writing the original SDIO snapshot...","جارٍ حفظ لقطة SDIO الأصلية..."),m_reduceMotion);
    m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);m_engine->requestSnapshot(f);
}
void MainWindow::openExtract()
{
    if(m_engine->isBusy() || m_demo)return;
    if(!m_catalog->native() || !m_catalog->selectedDrivers()){
        projectMessage(this,t("Extract drivers","استخراج التعريفات"),
            t("Scan, then select the local drivers to extract. No installation is performed.","افحص ثم حدد التعريفات المحلية المطلوب استخراجها. لا يتم تثبيت أي تعريف."));return;
    }
    const QString folder=QFileDialog::getExistingDirectory(this,t("Choose extraction folder","اختر مجلد الاستخراج"));
    if(folder.isEmpty())return;
    m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);
    m_scanOverlay->startOperation(t("Extracting driver files","استخراج ملفات التعريفات"),t("Preparing selected local packages...","جارٍ تجهيز الحزم المحلية المحددة..."),m_reduceMotion);
    m_engine->requestExtraction(m_catalog->buildPlan(false,true,true),folder);
}
void MainWindow::loadSnapshot()
{
    if(m_demo || !m_engine->hasSdioMatcher() || m_engine->isBusy())return;
    if(!QDir(m_driversPath).exists() || !QDir(m_indexesPath).exists()){
        navigate(2);return;
    }
    const QString file=QFileDialog::getOpenFileName(this,t("Load SDIO snapshot (read only)","تحميل لقطة SDIO للعرض فقط"),QString(),QStringLiteral("SDIO snapshot (*.snp)"));
    if(file.isEmpty())return;loadSnapshotFile(file);
}
void MainWindow::loadSnapshotFile(const QString &file){
    if(m_demo || m_engine->isBusy() || m_installation->isActive() || !m_engine->hasSdioMatcher())return;
    m_catalog->invalidateNative();
    m_engine->configure(m_driversPath,m_indexesPath,QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("logs")));
    m_scanClock->restart();m_scanOverlay->start(t("Matching saved snapshot...","جارٍ فحص اللقطة المحفوظة..."),m_reduceMotion);
    m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);
    m_engine->requestLoadSnapshot(file);
}
void MainWindow::openOptions(){navigate(3);}
void MainWindow::openToolsMenu()
{
    const bool idle=!m_engine->isBusy() && !m_installation->isActive();
    const QString unavailable=t("Finish the active operation or perform a native scan first.","أكمل العملية الحالية أو افحص بالمحرك الأصلي أولًا.");
    m_toolsDrawer->setActionAvailable(QStringLiteral("reindex"),idle && !m_demo && m_engine->hasSdioMatcher(),unavailable);
    m_toolsDrawer->setActionAvailable(QStringLiteral("index-report"),idle && !m_demo && m_engine->hasSdioMatcher(),unavailable);
    m_toolsDrawer->setActionAvailable(QStringLiteral("updates"),idle && !m_demo,unavailable);
    m_toolsDrawer->setActionAvailable(QStringLiteral("report"),idle,unavailable);
    m_toolsDrawer->setActionAvailable(QStringLiteral("snapshot"),idle && !m_demo && m_catalog->native(),unavailable);
    m_toolsDrawer->setActionAvailable(QStringLiteral("load-snapshot"),idle && !m_demo && m_engine->hasSdioMatcher(),unavailable);
    m_toolsDrawer->setActionAvailable(QStringLiteral("extract"),idle && !m_demo && m_catalog->selectedDrivers()>0,
        t("Select local drivers after scanning to extract their files.","حدد التعريفات المحلية بعد الفحص لاستخراج ملفاتها."));
    m_toolsDrawer->setActionAvailable(QStringLiteral("restore"),idle && !m_demo && m_engine->canInstall(),
        t("Requires a native installation build and an idle engine.","يتطلب نسخة تدعم التثبيت الفعلي وانتهاء العملية الحالية."));
    m_toolsDrawer->setActionAvailable(QStringLiteral("restore-driver"),idle && !m_demo && m_engine->canInstall() && DriverBackup::supported(),
        t("Saved drivers need Windows Vista or later and an idle engine.","التعريفات المحفوظة تحتاج ويندوز فيستا فأحدث وانتهاء العملية الحالية."));
    const QString windows=QString::fromLocal8Bit(qgetenv("SystemRoot"));
    const bool dism=QFileInfo(QDir(windows).filePath(QStringLiteral("System32/dism.exe"))).isFile() ||
        QFileInfo(QDir(windows).filePath(QStringLiteral("Sysnative/dism.exe"))).isFile();
    m_toolsDrawer->setActionAvailable(QStringLiteral("backup"),idle && !m_demo && dism && QSysInfo::windowsVersion()>=QSysInfo::WV_WINDOWS8_1,
        t("Windows 8.1 or later with DISM driver export is required.","تتطلب هذه الخاصية ويندوز 8.1 فأحدث مع DISM لتصدير التعريفات."));
    m_toolsDrawer->toggle();
}
void MainWindow::dispatchTool(const QString &id)
{
    if(id==QStringLiteral("report-bug")){BugReport::show(this);return;}
    if(id==QStringLiteral("updates")){openOnlinePackages();return;}
    if(id==QStringLiteral("offline")){navigate(2);return;}
    if(id==QStringLiteral("snapshot")){openSnapshot();return;}
    if(id==QStringLiteral("load-snapshot")){loadSnapshot();return;}
    if(id==QStringLiteral("extract")){openExtract();return;}
    if(id==QStringLiteral("restore-driver")){openDriverRestore();return;}
    if(id==QStringLiteral("restore")){
        if(m_demo || !m_engine->canInstall() || m_engine->isBusy())return;
        if(!projectMessage(this,t("Create restore point","إنشاء نقطة استعادة"),
            t("Create a Windows restore point now? Administrator rights and enabled System Protection are required.","إنشاء نقطة استعادة الآن؟ يتطلب صلاحيات المسؤول وتفعيل حماية النظام."),
            true,m_arabic))return;
        m_engine->configure(m_driversPath,m_indexesPath,QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("logs")));
        m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);
        m_scanOverlay->startOperation(t("Creating restore point","إنشاء نقطة استعادة"),t("Waiting for Windows System Protection...","في انتظار حماية نظام ويندوز..."),m_reduceMotion);
        m_engine->requestRestorePoint();return;
    }
    if(id==QStringLiteral("backup")){
        if(m_demo || m_engine->isBusy())return;
        const QString folder=QFileDialog::getExistingDirectory(this,
            t("Export installed third-party drivers (DISM; Windows 8.1+)","نسخ تعريفات الطرف الثالث المثبتة — DISM لويندوز 8.1 فأحدث"));
        if(folder.isEmpty())return;
        const QString output=QDir(folder).filePath(QStringLiteral("SDIO-backup-")+QUuid::createUuid().toString());
        if(!QDir().mkpath(output)){projectMessage(this,t("Backup","النسخ الاحتياطي"),t("Cannot create backup folder.","تعذّر إنشاء مجلد النسخ."));return;}
        m_engine->configure(m_driversPath,m_indexesPath,QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("logs")));
        m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);
        m_scanOverlay->startOperation(t("Backing up installed drivers","نسخ التعريفات المثبتة"),t("Windows is exporting third-party driver packages...","ويندوز يصدّر حزم تعريفات الطرف الثالث..."),m_reduceMotion);
        m_engine->requestBackup(output);return;
    }
    if(id==QStringLiteral("settings")){navigate(3);return;}
    if(id==QStringLiteral("license")){
        const QString file=QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("LICENSE-GPL-3.0.txt"));
        if(QFileInfo(file).isFile())QDesktopServices::openUrl(QUrl::fromLocalFile(file));
        else projectMessage(this,t("License","الترخيص"),
          t("GPLv3 license is included in the source package.","رخصة GPLv3 موجودة ضمن ملفات السورس."));
        return;
    }
    if(id==QStringLiteral("reindex") || id==QStringLiteral("index-report")){
        if(m_demo || m_engine->isBusy() || m_installation->isActive() || !m_engine->hasSdioMatcher())return;
        QString folder;if(id==QStringLiteral("index-report")){folder=QFileDialog::getExistingDirectory(this,t("Export original index text","تصدير الفهرس النصي الأصلي"));if(folder.isEmpty())return;}
        m_catalog->invalidateNative();m_engine->configure(m_driversPath,m_indexesPath,QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("logs")));
        m_scanClock->restart();m_scanOverlay->startOperation(t("Index maintenance","صيانة الفهارس"),t("Working with the original index engine. Large libraries can take some time.","جارٍ العمل بمحرك الفهرسة الأصلي. قد تستغرق المكتبات الكبيرة بعض الوقت."),m_reduceMotion);
        m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);m_engine->requestIndexMaintenance(id==QStringLiteral("reindex"),folder);return;
    }
    if(id==QStringLiteral("automation")){
        if(m_engine->isBusy())return;
        QJsonObject plan;try{plan=automationPlan(*m_catalog,m_drivers->createRestorePoint());}catch(const std::exception &e){projectMessage(this,t("Select drivers first","حدد التعريفات أولًا"),QString::fromUtf8(e.what()));return;}
        const QString path=QFileDialog::getSaveFileName(this,t("Export automation plan","تصدير خطة الأتمتة"),QStringLiteral("SDIO-install-plan.json"),QStringLiteral("JSON (*.json)"));if(path.isEmpty())return;QSaveFile file(path);const QByteArray bytes=QJsonDocument(plan).toJson();if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()){projectMessage(this,t("Cannot save plan","تعذر حفظ الخطة"),file.errorString());return;}
        projectMessage(this,t("Plan exported","تم تصدير الخطة"),t("The plan pins the exact devices and driver versions. Validate it with --validate-plan before intentional unattended installation. No installation was started.","الخطة تحدد الأجهزة وإصدارات التعريفات بدقة. تحقق منها باستخدام --validate-plan قبل التثبيت غير التفاعلي المقصود. لم يبدأ أي تثبيت."));return;
    }
    if(id==QStringLiteral("report")){
        if(m_engine->isBusy())return;
        const QString file=QFileDialog::getSaveFileName(this,t("Save local support report","حفظ تقرير الدعم محليًا"),QStringLiteral("SDIO-support.json"),QStringLiteral("JSON (*.json)"));
        if(file.isEmpty())return;
        QSaveFile out(file);const QByteArray bytes=QJsonDocument(supportReport(*m_catalog,m_lastInstallation,m_lastEngineError)).toJson();
        if(!out.open(QIODevice::WriteOnly) || out.write(bytes)!=bytes.size() || !out.commit()){
            projectMessage(this,t("Report could not be saved","تعذّر حفظ التقرير"),out.errorString(),false,m_arabic);return;
        }
        projectMessage(this,t("Report saved","تم حفظ التقرير"),
            t("The report contains device IDs, matching data and operation results. It was saved locally; nothing was uploaded.","التقرير يحتوي على معرّفات الأجهزة وبيانات المطابقة ونتائج العمليات. تم حفظه محليًا دون إرسال أي بيانات.")+QStringLiteral("\n")+file,false,m_arabic);
        return;
    }

#ifdef Q_OS_WIN
    // Windows tools are OS control-panel shortcuts, not SDIO driver operations.
    if(id==QStringLiteral("system-protection")){
        const QDir windows(QString::fromLocal8Bit(qgetenv("SystemRoot")));QString panel=windows.filePath(QStringLiteral("Sysnative/SystemPropertiesProtection.exe"));if(!QFileInfo(panel).isFile())panel=windows.filePath(QStringLiteral("System32/SystemPropertiesProtection.exe"));
        const bool ok=QFileInfo(panel).isFile()?QProcess::startDetached(panel):QProcess::startDetached(windows.filePath(QStringLiteral("System32/control.exe")),QStringList()<<QStringLiteral("sysdm.cpl,,4"));
        if(!ok)projectMessage(this,t("Cannot open tool","تعذّر فتح الأداة"),t("Open System Protection from Windows System Properties.","افتح حماية النظام من خصائص ويندوز."));return;
    }
    const QStringList ids=QStringList()<<QStringLiteral("uninstall")<<QStringLiteral("device-manager")
      <<QStringLiteral("system-properties")<<QStringLiteral("display-settings")
      <<QStringLiteral("power-options")<<QStringLiteral("network-connections")
      <<QStringLiteral("computer-management")<<QStringLiteral("control-panel")
      <<QStringLiteral("disk-management")<<QStringLiteral("task-manager")
      <<QStringLiteral("command-line");
    const QStringList apps=QStringList()<<QStringLiteral("appwiz.cpl")<<QStringLiteral("devmgmt.msc")
      <<QStringLiteral("sysdm.cpl")<<QStringLiteral("desk.cpl")
      <<QStringLiteral("powercfg.cpl")<<QStringLiteral("ncpa.cpl")
      <<QStringLiteral("compmgmt.msc")<<QStringLiteral("control.exe")
      <<QStringLiteral("diskmgmt.msc")<<QStringLiteral("taskmgr.exe")
      <<QStringLiteral("cmd.exe");
    const int index=ids.indexOf(id);
    if(index<0)return;
    const QString app=apps.at(index);
    bool ok=false;
    if(app.endsWith(QStringLiteral(".msc")))ok=QProcess::startDetached(QStringLiteral("mmc.exe"),QStringList()<<app);
    else if(app.endsWith(QStringLiteral(".cpl")))ok=QProcess::startDetached(QStringLiteral("control.exe"),QStringList()<<app);
    else ok=QProcess::startDetached(app);
    if(!ok)projectMessage(this,t("Cannot open tool","تعذّر فتح الأداة"),app);
#else
    projectMessage(this,QStringLiteral("Windows only"),QStringLiteral("Native Windows utilities require Windows."));
#endif
}

QPushButton *MainWindow::translatedBand(const char *en,const char *ar,const char *symbol,bool prominent,QWidget *parent)
{
    QPushButton *button=shellui::bandButton(t(en,ar),QString::fromLatin1(symbol),prominent,parent);
    button->setProperty("englishCopy",QString::fromUtf8(en));button->setProperty("arabicCopy",QString::fromUtf8(ar));return button;
}
void MainWindow::addDiagnosticRow(QVBoxLayout *rows,const char *caption,const QString &key)
{
    QFrame *row=new QFrame(rows->parentWidget());row->setObjectName(QStringLiteral("flatRow"));row->setProperty("diagnosticRow",true);
    QHBoxLayout *line=new QHBoxLayout(row);line->setContentsMargins(14,8,14,8);line->setSpacing(16);
    QLabel *heading=newLabel(QString::fromLatin1(caption),"diagCaption",row);line->addWidget(heading,2);
    QVBoxLayout *texts=new QVBoxLayout;texts->setSpacing(6);
    QLabel *value=newLabel(QStringLiteral("—"),"diagnosticValue",row);
    value->setTextInteractionFlags(Qt::TextSelectableByMouse);value->setTextFormat(Qt::PlainText);value->setProperty("skipTranslation",true);value->setProperty("diagnosticKey",key);
    texts->addWidget(value);
    if(key==QStringLiteral("memoryload")){m_memoryUsageBar=new QProgressBar(row);m_memoryUsageBar->setObjectName(QStringLiteral("diagnosticUsage"));m_memoryUsageBar->setRange(0,100);m_memoryUsageBar->setFixedHeight(6);m_memoryUsageBar->setTextVisible(false);m_memoryUsageBar->hide();texts->addWidget(m_memoryUsageBar);}
    line->addLayout(texts,3);rows->addWidget(row);
    m_diagValues.insert(key,value);m_diagCaptions.insert(key,heading);
}
QWidget *MainWindow::createDiagnostics()
{
    QWidget *page=newPage();QVBoxLayout *box;QWidget *body=shellui::pageBody(page,&box);QHBoxLayout *line;
    m_diagnosticsTitle=newLabel(QStringLiteral("System diagnostics"),"pageTitle",page);m_diagnosticsSubtitle=newLabel(QString(),"subText",page);
    QWidget *hero=shellui::pageHero(page,"diagnostics",m_diagnosticsTitle,m_diagnosticsSubtitle,&line);
    QPushButton *refresh=translatedBand("Refresh","تحديث","refresh",false,hero),*save=translatedBand("Save report…","حفظ تقرير…","save",false,hero);
    line->addWidget(refresh,0,Qt::AlignVCenter);line->addWidget(save,0,Qt::AlignVCenter);
    connect(refresh,&QPushButton::clicked,this,[this](){if(!m_engine->isBusy())updateDiagnostics();});
    connect(save,&QPushButton::clicked,this,[this](){dispatchTool(QStringLiteral("report"));});
    shellui::CardColumns *columns=new shellui::CardColumns(body);box->addWidget(columns);box->addStretch();
    struct Row {const char *caption,*key;};
    auto section=[&](const char *key,const char *title,const char *symbol,const QVector<Row> &rows){
        QLabel *heading=newLabel(QString::fromLatin1(title),"groupTitle",columns);
        shellui::GroupCard *card=shellui::sectionFace(columns,QString::fromLatin1(symbol),heading);
        card->setObjectName(QStringLiteral("diagnosticCard"));card->setProperty("tone",QString::fromLatin1(key));
        m_diagSections.insert(QString::fromLatin1(key),heading);
        for(const Row &row:rows)addDiagnosticRow(card->rows(),row.caption,QString::fromLatin1(row.key));
        columns->addCard(card);
    };
    section("system","Windows & computer","monitor",{{"Operating system","os"},{"Build / Windows release","build"},{"System architecture","architecture"},{"Computer name","computer"},{"System manufacturer","maker"},{"Model","model"},{"System uptime","uptime"},{"Power state","power"}});
    section("performance","Processor & memory","chip",{{"Processor","cpu"},{"Logical processors","logical"},{"Reported CPU clock","clock"},{"Installed RAM","memory"},{"Available RAM","memoryfree"},{"Memory usage","memoryload"}});
    section("firmware","Motherboard & firmware","settings",{{"Motherboard model","board"},{"Motherboard manufacturer","boardmaker"},{"Motherboard revision","boardversion"},{"BIOS version","bios"},{"BIOS vendor","biosvendor"},{"BIOS release date","biosdate"},{"Secure Boot","secureboot"},{"TPM (PnP device)","tpm"}});
    section("hardware","Devices & connectivity","layers",{{"Graphics adapters","graphics"},{"Screen resolution","resolution"},{"Display refresh rate","refresh"},{"Storage controllers / drives","storage"},{"Windows system volume","volume"},{"Network adapters","network"},{"Wireless interfaces","wireless"},{"Audio devices","audio"},{"Bluetooth devices","bluetooth"},{"USB controllers","usb"},{"Battery / ACPI","battery"},{"Devices / PnP warnings","issues"}});
    return page;
}

QWidget *MainWindow::createAbout()
{
    QWidget *page=newPage();QVBoxLayout *box;QWidget *body=shellui::pageBody(page,&box);box->setContentsMargins(0,0,0,0);
    m_about=new AboutPage(m_arabic,body);m_about->setObjectName(QStringLiteral("drpBody"));box->addWidget(m_about);return page;
}
void MainWindow::setProbeStatus(const QString &text){m_probeStatus->setText(text);m_probeStatus->setVisible(!text.trimmed().isEmpty());}
QWidget *MainWindow::createOffline()
{
    QWidget *page=newPage();QVBoxLayout *box;QWidget *body=shellui::pageBody(page,&box);QHBoxLayout *line;
    m_offlineTitle=translatedLabel("Driver packages & updates","حزم التعريفات والتحديثات","pageTitle",page);
    QWidget *hero=shellui::pageHero(page,"offline",m_offlineTitle,translatedLabel("Your offline library, ready when you need it.","مكتبة تعريفاتك، جاهزة وقت احتياجك.","subText",page),&line);
    m_probeButton=translatedBand("Scan driver library","فحص مكتبة التعريفات","scan",false,hero);
    m_onlineButton=translatedBand("Download indexes & packages...","تنزيل الفهارس والحزم...","download",true,hero);
    line->addWidget(m_probeButton,0,Qt::AlignVCenter);line->addWidget(m_onlineButton,0,Qt::AlignVCenter);
    m_toolsFolder=newLabel(QString(),"subText",body);m_toolsFolder->hide();

    QVBoxLayout *rows=shellui::sectionCard(box,QStringLiteral("layers"),translatedLabel("Keep your library ready","جهّز مكتبتك للتحديث","groupTitle",body));
    m_offlineStatus=newLabel(QString(),"libraryStatus",body);
    m_probeHint=translatedLabel("Download indexes, scan this computer, then get the packages you need.","نزّل الفهارس، وافحص جهازك، ثم احصل على الحزم المطلوبة.","subText",body);
    m_probeStatus=newLabel(QString(),"subText",body);m_probeStatus->hide();QVBoxLayout *words;
    shellui::settingRow(rows,QStringLiteral("check-circle"),m_offlineStatus,m_probeHint,QList<QWidget*>(),&words);words->addWidget(m_probeStatus);

    rows=shellui::sectionCard(box,QStringLiteral("folder"),translatedLabel("Library folders","مجلدات المكتبة","groupTitle",body));
    auto folder=[&](const char *symbol,QLabel *title,QLabel *hint,QLabel **path,QPushButton **browse){
        *browse=translatedButton("Choose folder","اختيار المجلد","outlineButton",body);(*browse)->setIcon(VectorIcons::icon(QStringLiteral("folder"),QColor("#17A69B"),18));
        *path=newLabel(QString(),"pathText",body);(*path)->setTextInteractionFlags(Qt::TextSelectableByMouse);
        QVBoxLayout *under;shellui::settingRow(rows,QString::fromLatin1(symbol),title,hint,QList<QWidget*>()<<*browse,&under);under->addWidget(*path);
    };
    folder("layers",translatedLabel("Driver archives","أرشيفات التعريفات","settingTitle",body),translatedLabel("The .7z packages used for installation.","حزم .7z المستخدمة في التثبيت.","subText",body),&m_driversFolder,&m_driversBrowse);
    folder("search",translatedLabel("Device indexes","فهارس الأجهزة","settingTitle",body),translatedLabel("Small files that help find matching versions.","ملفات صغيرة للعثور على الإصدارات المتوافقة.","subText",body),&m_indexesFolder,&m_indexesBrowse);
    QPushButton *portable=translatedButton("Create portable USB library...","إنشاء مكتبة USB محمولة...","outlineButton",body);portable->setIcon(VectorIcons::icon(QStringLiteral("usb"),QColor("#17A69B"),18));
    shellui::settingRow(rows,QStringLiteral("usb"),translatedLabel("Portable USB library","مكتبة USB محمولة","settingTitle",body),translatedLabel("Take the program and the packages this computer needs to another place.","انقل البرنامج والحزم التي يحتاجها هذا الجهاز إلى مكان آخر.","subText",body),QList<QWidget*>()<<portable);
    connect(portable,&QPushButton::clicked,this,[this](){if(m_engine->isBusy())return;QStringList packages;for(const DriverEntry &entry:m_catalog->entries())for(const DriverCandidate &candidate:entry.candidates)if(candidate.recommended && candidate.local && !packages.contains(candidate.packageSource,Qt::CaseInsensitive))packages<<candidate.packageSource;openPortableLibrary(this,m_driversPath,resolveIndexDirectory(m_indexesPath,m_driversPath),packages,m_arabic);});
    connect(m_onlineButton,&QPushButton::clicked,this,[this](){openOnlinePackages();});box->addStretch(1);return page;
}
QWidget *MainWindow::createSettings()
{
    QWidget *page=newPage();QVBoxLayout *box;QWidget *outer=shellui::pageBody(page,&box);box->setContentsMargins(28,0,28,14);QHBoxLayout *line;
    m_settingsTitle=newLabel(QStringLiteral("General settings"),"pageTitle",page);m_settingsHint=newLabel(QString(),"subText",page);
    QWidget *hero=shellui::pageHero(page,"settings",m_settingsTitle,m_settingsHint,&line);
    QPushButton *report=translatedBand("Report a problem","الإبلاغ عن مشكلة","bug",false,hero);line->addWidget(report,0,Qt::AlignVCenter);
    connect(report,&QPushButton::clicked,this,[this](){BugReport::show(this);});
    // The tabs bring their own room above them.
    hero->layout()->setContentsMargins(shellui::PageHero::Side,shellui::PageHero::Top,shellui::PageHero::Side,6);
    shellui::SettingsTabs *tabs=new shellui::SettingsTabs(outer);tabs->setObjectName(QStringLiteral("settingsTabs"));tabs->setElideMode(Qt::ElideRight);
    m_settingsTabs=tabs;box->addWidget(tabs);box->addStretch();
    QWidget *body=0;QVBoxLayout *root=0;
    auto category=[&](const char *en,const char *ar,const char *symbol){
        if(root)root->addStretch();
        body=new QWidget(tabs);body->setProperty("englishCopy",QString::fromUtf8(en));body->setProperty("arabicCopy",QString::fromUtf8(ar));
        tabs->addTab(body,VectorIcons::icon(QString::fromLatin1(symbol),QColor("#00AAA9"),20),t(en,ar));
        root=new QVBoxLayout(body);root->setContentsMargins(0,16,0,16);root->setSpacing(10);
    };
    auto section=[&](const char *en,const char *ar){return shellui::sectionCard(root,QString(),translatedLabel(en,ar,"groupTitle",body));};
    const int comboWidth=230;

    category("General","عام","settings");
    QVBoxLayout *rows=section("Language and window","اللغة والنافذة");
    m_langLabel=newLabel(QStringLiteral("App language"),"settingTitle",body);
    m_language=new SearchableLanguageCombo(body);
    const QList<QPair<QString,QString> > languages=OriginLanguages::available(QCoreApplication::applicationDirPath());
    for(int i=0;i<languages.size();++i)m_language->addItem(languages.at(i).second,languages.at(i).first);
    m_language->setObjectName(QStringLiteral("premiumCombo"));m_language->setFocusPolicy(Qt::ClickFocus);m_language->setFixedWidth(comboWidth);
    m_langNotice=newLabel(QString(),"subText",body);
    shellui::settingRow(rows,QStringLiteral("globe"),m_langLabel,m_langNotice,QList<QWidget*>()<<m_language);
    m_compactMenu=new shellui::DrpSwitch(QString(),body);m_compactMenu->setObjectName(QStringLiteral("compactMenu"));m_compactMenu->setAccessibleName(t("Compact menu","القائمة المصغرة"));m_compactMenu->setChecked(m_settings->value(QStringLiteral("ui/compactMenu"),false).toBool());
    connect(m_compactMenu,&QCheckBox::toggled,this,[this](bool value){m_settings->setValue(QStringLiteral("ui/compactMenu"),value);m_settings->sync();fitMenu(true);});
    shellui::settingRow(rows,QStringLiteral("panel-left"),translatedLabel("Compact menu","القائمة المصغرة","settingTitle",body),translatedLabel("Use an icon-only side menu.","استخدام قائمة جانبية تحتوي أيقونات فقط.","subText",body),QList<QWidget*>()<<m_compactMenu);
    QComboBox *zoom=new SearchableLanguageCombo(body);zoom->setObjectName(QStringLiteral("interfaceZoom"));zoom->setFixedWidth(120);
    const int current=UiScale::effectivePercent();const QSize base=qApp->desktop()->availableGeometry(this).size()*current/100;
    const int levels[]={75,85,90,100,110,125,150,175,200};for(int percent:levels){zoom->addItem(QString::number(percent)+QLatin1Char('%'),percent);QStandardItemModel *model=qobject_cast<QStandardItemModel*>(zoom->model());if(model && UiScale::fitPercent(percent,base)<percent)model->item(zoom->count()-1)->setEnabled(false);}
    if(zoom->findData(current)<0)zoom->addItem(QString::number(current)+QLatin1Char('%'),current);zoom->setCurrentIndex(zoom->findData(current));
    QPushButton *applyZoom=translatedButton("Apply size & reopen","تطبيق الحجم وإعادة الفتح","outlineButton",body);applyZoom->setObjectName(QStringLiteral("applyInterfaceZoom"));
    shellui::settingRow(rows,QStringLiteral("maximize"),translatedLabel("Interface size","حجم الواجهة","settingTitle",body),0,QList<QWidget*>()<<zoom<<applyZoom);
    connect(applyZoom,&QPushButton::clicked,this,[this,zoom](){if(m_engine->isBusy() || m_installation->isActive())return;const int percent=zoom->currentData().toInt();if(percent==UiScale::effectivePercent())return;
        if(!projectMessage(this,t("Interface size","حجم الواجهة"),t("Reopen the application to apply the selected size? Windows display settings stay as they are.","إعادة فتح البرنامج لتطبيق الحجم المختار؟ إعدادات عرض ويندوز ستبقى كما هي."),true,m_arabic))return;
        m_settings->setValue(QStringLiteral("ui/scalePercent"),percent);m_settings->sync();QStringList arguments;arguments<<QStringLiteral("--restart-after")<<QString::number(QCoreApplication::applicationPid())<<QStringLiteral("--no-splash");if(m_demo)arguments<<QStringLiteral("--demo");if(QProcess::startDetached(QCoreApplication::applicationFilePath(),arguments))qApp->quit();
    });
    rows=section("Snappy Driver Installer","مدير تعريفات الأجهزة");
    QPushButton *releases=translatedButton("Browse releases","تصفّح الإصدارات","outlineButton",body);releases->setIcon(VectorIcons::icon(QStringLiteral("github"),QColor("#17A69B"),18));releases->setProperty("projectReleaseLink",true);connect(releases,&QPushButton::clicked,this,[](){QDesktopServices::openUrl(QUrl(QStringLiteral("https://github.com/")+AppUpdate::projectRepository()+QStringLiteral("/releases")));});
    QPushButton *checkUpdate=translatedButton("Check application update...","البحث عن تحديث البرنامج...","primaryButton",body);
    shellui::settingRow(rows,QStringLiteral("refresh"),translatedLabel("Application updates","تحديثات البرنامج","settingTitle",body),translatedLabel("Browse Beta releases and release notes on GitHub. The update check follows Beta and stable releases.","تصفّح إصدارات البيتا والتغييرات على GitHub. فحص التحديث يتابع إصدارات البيتا والمستقرة.","subText",body),QList<QWidget*>()<<releases<<checkUpdate);
    connect(checkUpdate,&QPushButton::clicked,this,[this](){if(m_engine->isBusy() || m_installation->isActive()){projectMessage(this,t("Operation in progress","عملية قيد التنفيذ"),t("Finish the active operation before updating the application.","أكمل العملية الحالية قبل تحديث البرنامج."));return;}AppUpdate::check(this,AppUpdate::projectRepository());});

    category("Appearance","المظهر","palette");
    rows=section("Look and colors","الشكل والألوان");
    m_look=new SearchableLanguageCombo(body);m_look->setObjectName(QStringLiteral("appearanceSelector"));m_look->setFixedWidth(comboWidth);
    for(const auto &look:looks())m_look->addItem(look.second,look.first);
    m_look->setCurrentIndex(qMax(0,m_look->findData(m_themeMode)));
    connect(m_look,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this](int index){const QString mode=m_look->itemData(index).toString();QTimer::singleShot(0,this,[this,mode](){setLook(mode);});});
    shellui::settingRow(rows,QStringLiteral("spark"),translatedLabel("Appearance","المظهر","settingTitle",body),translatedLabel("Light and dark stay neutral. Modern Color carries the application colors.","الفاتح والداكن محايدان، ومودرن كلر يحمل ألوان البرنامج.","subText",body),QList<QWidget*>()<<m_look);
    m_accent=new AccentPicker(body);m_accent->setAccessibleName(t("Application color","لون البرنامج"));
    shellui::settingRow(rows,QStringLiteral("palette"),translatedLabel("Application color","لون البرنامج","settingTitle",body),translatedLabel("One color or a blend for the frame, the buttons and the cards.","لون واحد أو تدرّج للإطار والأزرار والكروت.","subText",body),QList<QWidget*>()<<m_accent);
    connect(m_accent,&AccentPicker::chosen,this,&MainWindow::saveAccent);
    m_motionLabel=newLabel(QStringLiteral("Reduce animations"),"settingTitle",body);
    m_motionSwitch=new ToggleSwitch(body);m_motionSwitch->setObjectName(QStringLiteral("reduceAnimations"));
    shellui::settingRow(rows,QStringLiteral("activity"),m_motionLabel,0,QList<QWidget*>()<<m_motionSwitch);
    QPushButton *load=translatedButton("Import & preview...","استيراد ومعاينة...","outlineButton",body),*save=translatedButton("Export theme...","تصدير الثيم...","outlineButton",body),*reset=translatedButton("Restore default","استعادة الافتراضي","outlineButton",body);
    QVBoxLayout *under;shellui::settingRow(rows,QStringLiteral("layers"),translatedLabel("Community themes","ثيمات المجتمع","settingTitle",body),translatedLabel("Import a theme, preview it, or export a starting point for your own design.","استورد ثيمًا وعاينه، أو صدّر عينة لتصميم ثيمك الخاص.","subText",body),QList<QWidget*>(),&under);
    m_themeName=newLabel(QString(),"pathText",body);under->addWidget(m_themeName);WrapLayout *themeButtons=new WrapLayout(false);themeButtons->addWidget(load);themeButtons->addWidget(save);themeButtons->addWidget(reset);under->addLayout(themeButtons);
    connect(load,&QPushButton::clicked,this,&MainWindow::importTheme);connect(save,&QPushButton::clicked,this,&MainWindow::exportTheme);connect(reset,&QPushButton::clicked,this,[this](){saveAccent(QString(),QString());});

    category("Library updates","تحديثات المكتبة","download");
    createLibraryUpdateSettings(root,body);

    category("Compatibility","التوافق","computer");
    rows=section("Another Windows version","إصدار ويندوز آخر");
    QToolButton *previewHelp=new CommandToolButton(body);previewHelp->setObjectName(QStringLiteral("compatibilityHelp"));previewHelp->setText(QStringLiteral("?"));previewHelp->setFixedSize(42,40);previewHelp->setToolTip(t("About compatibility preview","عن معاينة التوافق"));
    connect(previewHelp,&QToolButton::clicked,this,[this](){projectMessage(this,t("Compatibility preview","معاينة التوافق"),t("This view helps technicians prepare an offline driver library for another Windows version or architecture. It does not change Windows. Press Apply to scan that target; installation is disabled in preview. Restore default returns to this computer and refreshes its matches.","تساعد هذه المعاينة الفني على تجهيز مكتبة تعريفات لويندوز أو معمارية مختلفة، دون تغيير ويندوز نفسه. اضغط تطبيق لفحص الهدف المختار؛ التثبيت معطّل في المعاينة. استعادة الافتراضي ترجع لهذا الجهاز وتحدّث مطابقة تعريفاته."),false,m_arabic);});
    shellui::settingRow(rows,QStringLiteral("computer"),translatedLabel("Compatibility preview","معاينة التوافق","settingTitle",body),translatedLabel("For technicians: inspect matches for another Windows version or architecture when preparing an offline library. Installation stays disabled in preview.","لفني الصيانة: افحص المطابقات لويندوز أو معمارية مختلفة عند تجهيز مكتبة دون إنترنت. التثبيت معطّل أثناء المعاينة.","subText",body),QList<QWidget*>()<<previewHelp,&under);
    m_targetVersion=new SearchableLanguageCombo(body);m_targetVersion->setObjectName(QStringLiteral("targetWindows"));m_targetVersion->addItem(t("Current Windows","ويندوز الحالي"),0);
    const int versions[]={51,52,60,61,62,63,100,110};const char *names[]={"Windows XP","Windows XP x64","Windows Vista","Windows 7","Windows 8","Windows 8.1","Windows 10","Windows 11"};for(int i=0;i<8;++i)m_targetVersion->addItem(QString::fromLatin1(names[i]),versions[i]);
    m_targetArchitecture=new SearchableLanguageCombo(body);m_targetArchitecture->setObjectName(QStringLiteral("targetArchitecture"));m_targetArchitecture->addItem(t("Current architecture","المعمارية الحالية"),0);m_targetArchitecture->addItem(QStringLiteral("32-bit (x86)"),32);m_targetArchitecture->addItem(QStringLiteral("64-bit (x64)"),64);
    QPushButton *applyTarget=translatedButton("Apply","تطبيق","outlineButton",body),*resetTarget=translatedButton("Restore default","استعادة الافتراضي","outlineButton",body);applyTarget->setObjectName(QStringLiteral("applyTarget"));resetTarget->setObjectName(QStringLiteral("resetTarget"));
    m_targetVersion->setFixedWidth(comboWidth);m_targetArchitecture->setFixedWidth(comboWidth);WrapLayout *targets=new WrapLayout(false);targets->addWidget(m_targetVersion);targets->addWidget(m_targetArchitecture);targets->addWidget(applyTarget);targets->addWidget(resetTarget);under->addLayout(targets);
    auto applyCompatibility=[this](){if(m_engine->isBusy() || m_installation->isActive())return;int version=m_targetVersion->currentData().toInt(),architecture=m_targetArchitecture->currentData().toInt();if(version==51)architecture=32;else if(version==52 || version==110)architecture=64;if(m_targetVersion->currentData().toInt()==0 && m_targetArchitecture->currentData().toInt()==0)architecture=0;
        {QSignalBlocker blocked(m_targetArchitecture);m_targetArchitecture->setCurrentIndex(m_targetArchitecture->findData(architecture));}
        if(version==m_engine->previewVersion() && architecture==m_engine->previewArchitecture() && (!m_catalog->native() || m_catalog->nativeSnapshot().generation))return;
        m_engine->setPreviewTarget(version,architecture);m_catalog->invalidateNative();beginScan();};
    connect(applyTarget,&QPushButton::clicked,this,applyCompatibility);
    connect(resetTarget,&QPushButton::clicked,this,[this,applyCompatibility](){if(m_engine->isBusy() || m_installation->isActive())return;{QSignalBlocker v(m_targetVersion),a(m_targetArchitecture);m_targetVersion->setCurrentIndex(0);m_targetArchitecture->setCurrentIndex(0);}applyCompatibility();});
    root->addStretch();
    return page;
}
// ---- The look: four of its own and one that follows Windows ----
QList<QPair<QString,QString> > MainWindow::looks()const
{
    const QString light=t("Light","فاتح"),dark=t("Dark","داكن"),modern=t("Modern Color","مودرن كلر")+QStringLiteral(" · ");
    QList<QPair<QString,QString> > all;
    all<<qMakePair(QStringLiteral("modern"),modern+light)<<qMakePair(QStringLiteral("modern-dark"),modern+dark)
       <<qMakePair(QStringLiteral("light"),light)<<qMakePair(QStringLiteral("dark"),dark)<<qMakePair(QStringLiteral("system"),t("Follow Windows","اتباع ويندوز"));
    return all;
}
void MainWindow::loadColors()
{
    const bool modern=ThemePreference::colored(m_themeMode);Theme::setModern(modern);
    try{
        const QJsonObject pack=m_sessionTheme.isEmpty()?QJsonDocument::fromJson(m_settings->value(QStringLiteral("theme/document")).toByteArray()).object():m_sessionTheme;
        if(!pack.isEmpty()){Theme::setDocument(pack);return;}
    }catch(const std::exception&){}
    const QString place=modern?QStringLiteral("theme/accent"):QStringLiteral("theme/calm");
    const QString start=m_settings->value(place+QStringLiteral("Start")).toString();
    if(start.isEmpty() && !modern)Theme::setAccent(Theme::calmAccent(false),Theme::calmAccent(true));
    else Theme::setAccent(start,m_settings->value(place+QStringLiteral("End")).toString());
}
void MainWindow::saveAccent(const QString &start,const QString &end)
{
    const bool modern=ThemePreference::colored(m_themeMode);
    const QString place=modern?QStringLiteral("theme/accent"):QStringLiteral("theme/calm");
    if(start.isEmpty() || (!modern && start==Theme::calmAccent(false) && end==Theme::calmAccent(true))){
        m_settings->remove(place+QStringLiteral("Start"));m_settings->remove(place+QStringLiteral("End"));
    }else{m_settings->setValue(place+QStringLiteral("Start"),start);m_settings->setValue(place+QStringLiteral("End"),end);}
    m_settings->remove(QStringLiteral("theme/document"));m_sessionTheme=QJsonObject();m_settings->sync();
    loadColors();applyTheme();
}
void MainWindow::setLook(const QString &mode)
{
    if(mode.isEmpty() || mode==m_themeMode)return;
    // The page and its colours change behind one picture of the old look.
    Curtain *before=isVisible()?Curtain::over(this,rect()):0;
    m_themeMode=mode;m_dark=ThemePreference::effective(mode);
    loadColors();applyTheme();saveSettings();
    if(before)before->reveal(this,0);
}
void MainWindow::lookMenu(QWidget *button)
{
    ProjectMenu menu(this);menu.anchorTo(button);QString wanted;
    for(const auto &look:looks()){
        QAction *item=menu.addAction(look.second);const QString mode=look.first;item->setCheckable(true);item->setChecked(m_themeMode==mode);
        connect(item,&QAction::triggered,this,[&wanted,mode](){wanted=mode;});
    }
    menu.addSeparator();
    connect(menu.addAction(t("Choose colors…","اختيار الألوان…")),&QAction::triggered,this,[&wanted](){wanted=QStringLiteral("palette");});
    menu.exec(button->mapToGlobal(QPoint(0,button->height())));
    if(wanted==QStringLiteral("palette"))openPalette(button);else setLook(wanted);
}
// The panel belongs to the window, so the page can take each colour while it is open.
void MainWindow::openPalette(QWidget *field)
{
    if(m_palette)return;
    AccentPicker *picker=new AccentPicker(this);picker->hide();picker->setFixedSize(field->size());picker->move(field->mapTo(this,QPoint()));
    picker->setChoice(Theme::accentStart(),Theme::accentEnd());m_palette=picker;
    connect(picker,&AccentPicker::chosen,this,&MainWindow::saveAccent);
    connect(picker,&AccentPicker::panelClosed,this,[this,picker](){m_palette=0;picker->deleteLater();});
    picker->openPanel();
}
void MainWindow::importTheme(){
    if(m_engine->isBusy() || m_installation->isActive())return;
    const QString path=QFileDialog::getOpenFileName(this,t("Import community theme","استيراد ثيم"),QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("themes")),QStringLiteral("Theme (*.sdi-theme.json *.json)"));if(path.isEmpty())return;
    const QJsonObject previous=Theme::document();
    try{
        const QJsonObject candidate=Theme::readPack(path);Theme::setDocument(candidate);applyTheme();
        RoundedDialog preview(this);preview.setStyleSheet(Theme::styleSheet(m_dark));preview.setMinimumWidth(520);QVBoxLayout *frame=new QVBoxLayout(&preview);frame->setContentsMargins(0,0,0,0);frame->setSpacing(0);frame->addWidget(new DialogHeader(t("Theme preview","معاينة الثيم"),QStringLiteral("layers"),&preview,m_arabic));
        QWidget *body=new QWidget(&preview);QVBoxLayout *layout=new QVBoxLayout(body);layout->setContentsMargins(26,24,26,24);layout->setSpacing(15);QLabel *title=newLabel(candidate.value(QStringLiteral("name")).toString(),"dialogTitle",body);title->setTextFormat(Qt::PlainText);layout->addWidget(title);
        QLabel *author=newLabel(t("Designed by: ","تصميم: ")+candidate.value(QStringLiteral("author")).toString(),"subText",body);author->setTextFormat(Qt::PlainText);layout->addWidget(author);
        AccentCard *sample=new AccentCard(body);sample->setMinimumHeight(84);layout->addWidget(sample);layout->addWidget(newLabel(t("The application behind this window shows the selected palette. Apply it to keep it, or cancel to restore your previous theme.","البرنامج خلف هذه النافذة يعرض ألوان الثيم. طبّقه للاحتفاظ به، أو ألغِ للرجوع للثيم السابق."),"bodyText",body));
        QHBoxLayout *buttons=new QHBoxLayout;ActionButton *cancel=new ActionButton(t("Cancel","إلغاء"),body),*accept=new ActionButton(t("Apply theme","تطبيق الثيم"),body);cancel->setObjectName(QStringLiteral("outlineButton"));accept->setObjectName(QStringLiteral("primaryButton"));cancel->setDefault(true);buttons->addWidget(cancel);buttons->addWidget(accept);layout->addLayout(buttons);frame->addWidget(body);connect(cancel,&QPushButton::clicked,&preview,&QDialog::reject);connect(accept,&QPushButton::clicked,&preview,&QDialog::accept);
        if(preview.exec()==QDialog::Accepted){m_sessionTheme=QJsonObject();m_settings->setValue(QStringLiteral("theme/document"),QJsonDocument(candidate).toJson(QJsonDocument::Compact));m_settings->sync();m_themeName->setText(candidate.value(QStringLiteral("name")).toString());}
        else {Theme::setDocument(previous);applyTheme();}
    }catch(const std::exception &error){Theme::setDocument(previous);applyTheme();projectMessage(this,t("Theme could not be loaded","تعذّر تحميل الثيم"),QString::fromUtf8(error.what()));}
}
void MainWindow::exportTheme(){
    QString path=QFileDialog::getSaveFileName(this,t("Export community theme","تصدير الثيم"),Theme::document().value(QStringLiteral("id")).toString()+QStringLiteral(".sdi-theme.json"),QStringLiteral("Theme (*.sdi-theme.json)"));if(path.isEmpty())return;if(!path.endsWith(QStringLiteral(".json"),Qt::CaseInsensitive))path+=QStringLiteral(".sdi-theme.json");
    try{Theme::writePack(path,Theme::document());}catch(const std::exception &error){projectMessage(this,t("Cannot save theme","تعذّر حفظ الثيم"),QString::fromUtf8(error.what()));}
}
void MainWindow::chooseDriversFolder()
{
    if(m_engine->isBusy())return;
    const QString f=QFileDialog::getExistingDirectory(this,t("Choose drivers folder","اختر مجلد التعريفات"),m_driversPath);
    if(!f.isEmpty()){m_catalog->invalidateNative();m_driversPath=f;m_settings->setValue(QStringLiteral("driversPath"),f);updateOffline();}
}
void MainWindow::chooseIndexesFolder()
{
    if(m_engine->isBusy())return;
    const QString f=QFileDialog::getExistingDirectory(this,t("Choose indexes folder","اختر مجلد الفهارس"),m_indexesPath);
    if(!f.isEmpty()){m_catalog->invalidateNative();m_indexesPath=f;m_settings->setValue(QStringLiteral("indexesPath"),f);updateOffline();}
}
void MainWindow::onNativeSnapshot(const sdiomodern::Snapshot &snapshot)
{
    if(m_scanOverlay)m_scanOverlay->setStage(m_arabic?QString::fromUtf8("تجهيز قائمة التعريفات..."):
        QStringLiteral("Preparing the driver list..."));
    const qint64 engineMs=m_scanClock->isValid()?m_scanClock->elapsed():0;
    QElapsedTimer uiTime;uiTime.start();
    m_catalog->replaceNative(snapshot);
    const qint64 listingMs=uiTime.elapsed();
    if(m_scanOverlay)m_scanOverlay->finish();
    m_drivers->setBusy(false);m_titleBar->setRefreshEnabled(true);m_probeButton->setEnabled(true);
    std::size_t candidates=0,local=0;
    for(std::size_t i=0;i<snapshot.devices.size();++i)
        for(std::size_t j=0;j<snapshot.devices[i].candidates.size();++j){++candidates;if(snapshot.devices[i].candidates[j].local)++local;}
    const QString text=QStringLiteral("Native Origin: %1 devices, %2 actual candidates, %3 local. %4")
        .arg(static_cast<qulonglong>(snapshot.devices.size())).arg(static_cast<qulonglong>(candidates)).arg(static_cast<qulonglong>(local))
        .arg(snapshot.capabilities.localInstall?QStringLiteral("Experimental installation available after explicit confirmation."):
             QStringLiteral("Matching-only build; installation locked."));
    const QString timing=QStringLiteral("Origin scan: %1 ms; Qt list: %2 ms. ").arg(engineMs).arg(listingMs);
    m_drivers->setStatus((m_engine->previewVersion() || m_engine->previewArchitecture())?t("Compatibility preview · Installation is disabled.","معاينة التوافق · التثبيت معطّل."):(m_lastInstallation.rebootRequired?t("Windows requested a restart. Some installed versions are reported only after reboot.","طلب ويندوز إعادة تشغيل الجهاز؛ بعض الإصدارات المثبّتة لا تظهر إلا بعد إعادة التشغيل."):QString()));setProbeStatus(t("Scan complete. Your driver matches are ready.","اكتمل الفحص. مطابقة التعريفات جاهزة."));
    Q_UNUSED(text);Q_UNUSED(timing);
    m_titleBar->setStatus(QStringLiteral("ORIGIN NATIVE - REAL MATCHES"));refreshLibraryNotice();
    restorePendingSelection();
    // Show scan results before a separate expensive SetupAPI diagnostics enumeration.
    // In particular, avoid blocking the very first paint of a large offline list.
    QTimer::singleShot(m_openingActive?2300:250,this,[this](){if(!m_engine->isBusy())updateDiagnostics();});
    finishOpening();
    if(m_closeWhenIdle)QTimer::singleShot(0,this,SLOT(close()));
}
void MainWindow::restorePendingSelection()
{
    // Written only when an installation asked to reopen as administrator; used once.
    if(m_demo || !m_settings->contains(QStringLiteral("pendingSelection/items")))return;
    const QJsonArray state=QJsonDocument::fromJson(m_settings->value(QStringLiteral("pendingSelection/items")).toByteArray()).array();
    const qint64 age=m_settings->value(QStringLiteral("pendingSelection/savedUtc")).toDateTime().secsTo(QDateTime::currentDateTimeUtc());
    m_settings->remove(QStringLiteral("pendingSelection"));m_settings->sync();
    if(state.isEmpty() || age<0 || age>1800)return;
    const int restored=m_catalog->restoreSelection(state);
    m_drivers->setStatus(t("Selection restored: %1 of %2 drivers. Review it, then start the installation.","تمت استعادة التحديد: %1 من %2 تعريف. راجعه ثم ابدأ التثبيت.").arg(restored).arg(state.size()));
}
void MainWindow::onNativeProgress(const sdiomodern::Event &event)
{
    if(m_installation->isLive())m_installation->applyNativeEvent(event);
    else {
        const QString stage=QString::fromStdWString(event.message);
        if(m_scanOverlay && m_scanOverlay->isActive())m_scanOverlay->setStage(stage);
        if(m_openingActive && !m_openingEnding)m_opening->setText(UiLanguage::text(stage));
        m_drivers->setStatus(stage);
    }
}
void MainWindow::onNativeFinished(const sdiomodern::InstallReport &report)
{
    m_lastInstallation=report;
    m_installation->finishNative(report);m_catalog->invalidateNative();m_installation->offerDriverRestore(!DriverBackup::list(DriverBackup::defaultRoot()).isEmpty());
    m_drivers->setBusy(false);m_titleBar->setRefreshEnabled(true);m_probeButton->setEnabled(true);
    m_drivers->setStatus(QStringLiteral("Installation session finished. Scan again before making another selection."));
    if(report.error.empty() && report.rebootRequired && !report.cancelled && m_drivers->rebootAfter() && !m_closeWhenIdle){
        bool succeeded=!report.items.empty();for(const auto &item:report.items)if(item.outcome!=sdiomodern::Outcome::Success)succeeded=false;
        if(succeeded)restartPrompt(this);
    }
    if(m_closeWhenIdle)QTimer::singleShot(0,this,SLOT(close()));
    else if(!report.items.empty() || report.restoreFailed){QTimer *refresh=new QTimer(this);refresh->setObjectName(QStringLiteral("postInstallRefresh"));refresh->setInterval(40);connect(refresh,&QTimer::timeout,this,[this,refresh](){if(m_demo || m_closeWhenIdle){refresh->stop();refresh->deleteLater();return;}if(m_engine->isBusy())return;refresh->stop();refresh->deleteLater();m_catalog->replace(QVector<DeviceInfo>(),false);m_drivers->setBusy(true);m_titleBar->setRefreshEnabled(false);m_probeButton->setEnabled(false);m_drivers->setStatus(t("Refreshing matches after installation...","تحديث المطابقة بعد التثبيت..."));m_scanClock->restart();m_engine->requestInventory(false);});refresh->start();}
}
void MainWindow::onEngineError(const QString &reason)
{
    m_pendingInf.clear();
    m_lastEngineError=reason;
    if(m_scanOverlay)m_scanOverlay->finish();
    if(!m_demo)m_catalog->invalidateNative();
    if(m_installation->isLive())m_installation->failNative(reason);
    m_drivers->setBusy(false);m_titleBar->setRefreshEnabled(true);m_probeButton->setEnabled(true);
    m_drivers->setStatus(reason);setProbeStatus(reason);m_titleBar->setStatus(QStringLiteral("ENGINE NOT READY"));
    if(m_openingActive){m_openingMessage=reason;finishOpening();if(m_closeWhenIdle)QTimer::singleShot(0,this,SLOT(close()));}
    else if(!m_closeWhenIdle)projectMessage(this,QStringLiteral("Native engine stopped"),reason);
    else QTimer::singleShot(0,this,SLOT(close()));
}

void MainWindow::updateOffline()
{
    refreshLibraryNotice();
    m_driversFolder->setText(m_driversPath);m_indexesFolder->setText(m_indexesPath);
    m_toolsFolder->setText(QDir(m_toolsPath).exists()?m_toolsPath:QStringLiteral("Not present (optional)"));
    const QDir drivers(m_driversPath),indexes(resolveIndexDirectory(m_indexesPath,m_driversPath));
    const int count=drivers.exists()?drivers.entryList(QStringList()<<QStringLiteral("*.7z"),QDir::Files|QDir::Hidden|QDir::System).size():0;
    const int idx=indexes.exists()?indexes.entryList(QStringList()<<QStringLiteral("*.bin"),QDir::Files|QDir::Hidden|QDir::System).size():0;
    const bool ready=drivers.exists() && indexes.exists() && count>0 && idx>0;
    m_offlineStatus->setText(t("%1 packages  ·  %2 indexes  ·  %3","%1 حزمة  ·  %2 فهرس  ·  %3").arg(count).arg(idx).arg(ready?t("Library ready","المكتبة جاهزة"):t("Choose your folders to get started","اختر المجلدات للبدء")));
    m_offlineStatus->setText(m_offlineStatus->text()+QStringLiteral(" · ")+UiLanguage::text(libraryFamily(m_driversPath,indexes.absolutePath())));
    m_probeHint->setText(t("Download indexes, scan this computer, then get the packages you need.","نزّل الفهارس، وافحص جهازك، ثم احصل على الحزم المطلوبة."));

}
QString MainWindow::regValue(const QString &path,const QString &value) const
{
#ifdef Q_OS_WIN
    QSettings reg(path,QSettings::NativeFormat);
    const QString result=reg.value(value).toString().trimmed();
    return result.isEmpty()?QStringLiteral("—"):result;
#else
    Q_UNUSED(path);Q_UNUSED(value);
    return QStringLiteral("—");
#endif
}
QString MainWindow::firstByClass(const QString &needle) const
{
    const QVector<DriverEntry> &entries=m_catalog->entries();
    for(int i=0;i<entries.size();++i){
        const DeviceInfo &d=entries.at(i).device;
        if(d.classKey().contains(needle,Qt::CaseInsensitive))return d.name;
    }
    return QStringLiteral("—");
}
void MainWindow::updateDiagnostics()
{
    QVector<DeviceInfo> devices;
    const QVector<DriverEntry> &entries=m_catalog->entries();
    devices.reserve(entries.size());
    for(int i=0;i<entries.size();++i)devices.append(entries.at(i).device);
    m_diagnosticFacts=SystemProfile::collect(devices,m_demo);renderDiagnostics();showSummary();
}
void MainWindow::renderDiagnostics()
{
    for(QMap<QString,QLabel*>::const_iterator it=m_diagValues.constBegin();it!=m_diagValues.constEnd();++it){
        const QString raw=m_diagnosticFacts.value(it.key(),QStringLiteral("—"));
        const QString value=SystemProfile::displayValue(it.key(),raw);
        it.value()->setProperty("rawDiagnosticValue",raw);
        it.value()->setLayoutDirection(UiLanguage::isRtl()?Qt::RightToLeft:Qt::LeftToRight);
        it.value()->setAlignment(Qt::AlignAbsolute|(UiLanguage::isRtl()?Qt::AlignRight:Qt::AlignLeft)|Qt::AlignVCenter);
        it.value()->setText(value);
        it.value()->setToolTip(value);
    }
    if(m_memoryUsageBar){bool ok=false;const int usage=m_diagnosticFacts.value(QStringLiteral("memoryload")).section(QLatin1Char('%'),0,0).toInt(&ok);m_memoryUsageBar->setVisible(ok && usage>=0 && usage<=100);if(ok)m_memoryUsageBar->setValue(usage);}
}
void MainWindow::translateDiagnostics()
{
    struct Caption {const char *key;const char *en;const char *ar;};
    static const Caption captions[]={
        {"os","Operating system","نظام التشغيل"},{"build","Build / Windows release","بنية ويندوز وإصداره"},
        {"architecture","System architecture","معمارية النظام"},{"computer","Computer name","اسم الكمبيوتر"},
        {"maker","System manufacturer","الشركة المصنّعة"},{"model","Model","موديل الجهاز"},
        {"cpu","Processor","المعالج"},{"logical","Logical processors","المعالجات المنطقية"},
        {"clock","Reported CPU clock","تردد المعالج المسجّل"},{"memory","Installed RAM","الذاكرة المثبّتة"},
        {"memoryfree","Available RAM","الذاكرة المتاحة"},{"memoryload","Memory usage","استخدام الذاكرة"},
        {"board","Motherboard model","موديل اللوحة الأم"},{"boardmaker","Motherboard manufacturer","الشركة المصنّعة للوحة"},
        {"boardversion","Motherboard revision","إصدار اللوحة الأم"},{"bios","BIOS version","إصدار BIOS"},
        {"biosvendor","BIOS vendor","الشركة المصنّعة لـ BIOS"},{"biosdate","BIOS release date","تاريخ BIOS"},
        {"secureboot","Secure Boot","التمهيد الآمن"},{"uptime","System uptime","مدة التشغيل"},
        {"power","Power state","حالة الطاقة"},{"graphics","Graphics adapters","كروت الشاشة"},
        {"resolution","Screen resolution","دقة الشاشة"},{"storage","Storage controllers / drives","وحدات التخزين والمتحكمات"},
        {"volume","Windows system volume","قرص نظام ويندوز"},{"network","Network adapters","محولات الشبكة"},
        {"wireless","Wireless interfaces","الشبكات اللاسلكية"},{"audio","Audio devices","أجهزة الصوت"},
        {"bluetooth","Bluetooth devices","أجهزة بلوتوث"},{"usb","USB controllers","متحكمات USB"},
        {"battery","Battery / ACPI","البطارية وACPI"},{"tpm","TPM (PnP device)","شريحة TPM"},
        {"issues","Devices / PnP warnings","الأجهزة وتحذيرات ويندوز"},
        {"refresh","Display refresh rate","معدل تحديث الشاشة"}
    };
    for(unsigned i=0;i<sizeof(captions)/sizeof(captions[0]);++i){
        const QString key=QString::fromLatin1(captions[i].key);
        QLabel *item=m_diagCaptions.value(key,0);
        if(item)item->setText(m_arabic?QString::fromUtf8(captions[i].ar):QString::fromLatin1(captions[i].en));
    }
    struct Section {const char *key;const char *en;const char *ar;};
    static const Section sections[]={
        {"system","Windows & computer","ويندوز والكمبيوتر"},
        {"performance","Processor & memory","المعالج والذاكرة"},
        {"firmware","Motherboard & firmware","اللوحة الأم والبرامج الثابتة"},
        {"hardware","Devices & connectivity","الأجهزة والاتصال"}
    };
    for(unsigned i=0;i<sizeof(sections)/sizeof(sections[0]);++i){
        QLabel *item=m_diagSections.value(QString::fromLatin1(sections[i].key),0);
        if(item)item->setText(m_arabic?QString::fromUtf8(sections[i].ar):QString::fromLatin1(sections[i].en));
    }
    if(m_diagnosticsSubtitle)m_diagnosticsSubtitle->setText(m_arabic?
       QString::fromUtf8("اللوحة الأم وBIOS والمكونات وبيانات ويندوز · قراءة محلية فقط"):
       QStringLiteral("Motherboard, firmware, components and Windows information · local / read only"));
}
void MainWindow::updateLanguage(int index)
{
    if(index<0)return;
    m_languageCode=m_language->itemData(index).toString();
    m_arabic=(m_languageCode==QStringLiteral("arabic"));
    UiLanguage::setLanguage(m_languageCode);
    saveSettings();translateUi();
}
void MainWindow::refreshSystemTheme()
{
    if(m_themeMode!=QStringLiteral("system") || ThemePreference::systemDark()==m_dark)return;
    m_dark=!m_dark;loadColors();applyTheme();saveSettings();
}
// The switch of the person comes first; the small idle details also rest on battery.
void MainWindow::applyMotion()
{
    qApp->setProperty("reduceMotion",m_reduceMotion);
    qApp->setProperty("idleMotion",!m_reduceMotion && !Motion::environment().battery);
}

void MainWindow::updateReduceMotion(bool enabled)
{
    m_reduceMotion=enabled;m_settings->setValue(QStringLiteral("reduceMotion"),enabled);saveSettings();
    applyMotion();
    m_drivers->setAnimations(!enabled);
    m_toolsDrawer->setMotionEnabled(!enabled);
    m_motionSwitch->setMotionEnabled(!enabled);
}
void MainWindow::saveSettings()
{
    m_settings->setValue(QStringLiteral("installation/restorePointRequired"),m_drivers->createRestorePoint());m_settings->setValue(QStringLiteral("installation/rebootAfter"),m_drivers->rebootAfter());m_settings->setValue(QStringLiteral("installation/backupDrivers"),m_drivers->backupDrivers());
    m_settings->setValue(QStringLiteral("language"),m_languageCode);
    m_settings->setValue(QStringLiteral("dark"),m_dark);
    m_settings->setValue(QStringLiteral("theme/mode"),m_themeMode);
    m_settings->sync();
}
void MainWindow::applyTheme()
{
    setProperty("darkMode",m_dark);
    setStyleSheet(Theme::styleSheet(m_dark));VectorIcons::refresh(this);
    m_drivers->setDark(m_dark);m_titleBar->setDark(m_dark);m_motionSwitch->setDark(m_dark);
    m_toolsDrawer->restyle();m_opening->restyle(m_dark);m_about->setArabic(m_arabic);m_installation->restyle();
    {QSignalBlocker quiet(m_look);m_look->setCurrentIndex(qMax(0,m_look->findData(m_themeMode)));}
    m_accent->setChoice(Theme::accentStart(),Theme::accentEnd());
    m_themeName->setText(Theme::document().value(QStringLiteral("name")).toString());
    for(QWidget *top:QApplication::topLevelWidgets()){if(top==this)continue;bool owned=false;for(QWidget *owner=top->parentWidget();owner;owner=owner->parentWidget())if(owner==this){owned=true;break;}if(!owned)continue;if(top->property("darkMode").isValid())top->setProperty("darkMode",m_dark);if(dynamic_cast<RoundedDialog*>(top))top->setStyleSheet(Theme::styleSheet(m_dark));top->update();}
    for(QWidget *part:findChildren<QWidget*>())part->update();
}
void MainWindow::translateUi()
{
    setWindowTitle(t("Snappy Driver Installer","مدير تعريفات الأجهزة"));
    setProperty("rtl",UiLanguage::isRtl());applyTheme();
    for(QLabel *label:findChildren<QLabel*>())if(label->property("englishCopy").isValid())label->setText(label->property(m_arabic?"arabicCopy":"englishCopy").toString());
    for(QAbstractButton *button:findChildren<QAbstractButton*>())if(button->property("englishCopy").isValid()){button->setText(button->property(m_arabic?"arabicCopy":"englishCopy").toString());if(button->property("onBanner").toBool() || button->property("prominent").toBool()){button->setToolTip(t(button->property("englishCopy").toString().toUtf8(),button->property("arabicCopy").toString().toUtf8()));button->setAccessibleName(button->toolTip());}}
    for(int i=0;i<m_settingsTabs->count();++i){const QWidget *tab=m_settingsTabs->widget(i);m_settingsTabs->setTabText(i,t(tab->property("englishCopy").toString().toUtf8(),tab->property("arabicCopy").toString().toUtf8()));}
    {QSignalBlocker quiet(m_look);const auto all=looks();for(int i=0;i<all.size();++i)m_look->setItemText(i,all[i].second);}
    m_targetVersion->setItemText(0,t("Current Windows","ويندوز الحالي"));m_targetArchitecture->setItemText(0,t("Current architecture","المعمارية الحالية"));
    m_about->setArabic(m_arabic);
    m_sidebar->setArabic(m_arabic);
    m_sidebar->applyOriginLanguage(QCoreApplication::applicationDirPath(),m_languageCode);
    m_toolsDrawer->setArabic(m_arabic);
    m_titleBar->setArabic(m_arabic);
    m_titleBar->setStatus(m_demo?QStringLiteral("DEMO MODE"):m_engine->canInstall()?QStringLiteral("NATIVE INSTALL - TEST ONLY"):QStringLiteral("NATIVE OFFLINE MATCHER"));
    m_drivers->setArabic(m_arabic);
    m_drivers->applyOriginLanguage(QCoreApplication::applicationDirPath(),m_languageCode);
    m_installation->setArabic(m_arabic);
    m_installation->setAvailability(m_engine->canInstall(),m_demo);
    m_diagnosticsTitle->setText(t("System diagnostics","تشخيص النظام"));
    translateDiagnostics();renderDiagnostics();showSummary();
    m_offlineTitle->setText(t("Driver packages & updates","حزم التعريفات والتحديثات"));
    m_probeButton->setText(t("Scan driver library","فحص مكتبة التعريفات"));
    m_onlineButton->setText(t("Download indexes & packages...","تنزيل الفهارس والحزم..."));
    m_onlineButton->setEnabled(!m_demo && !m_engine->isBusy());
    m_settingsTitle->setText(t("General settings","الإعدادات العامة"));
    m_langLabel->setText(t("App language","لغة التطبيق"));
    if(m_langNotice)m_langNotice->setText(t("All interface languages are included for offline use. Community translations can be improved in the project repository.","كل لغات الواجهة مدمجة للعمل دون إنترنت. يمكن تحسين الترجمات المجتمعية من مستودع المشروع."));
    const QString appDir=QCoreApplication::applicationDirPath();
    const QString originalLang=OriginLanguages::text(appDir,m_languageCode,QStringLiteral("STR_LANG"));
    if(!m_arabic && !originalLang.isEmpty())m_langLabel->setText(originalLang);
    m_motionLabel->setText(t("Reduce animations","تقليل الحركات"));
    m_settingsHint->setText(t("Defaults are built in. Your preferences are saved in your Windows account without a configuration file beside the EXE.",
      "الإعدادات الافتراضية مدمجة. اختياراتك محفوظة لحساب ويندوز بدون ملف إعدادات بجوار EXE."));
    m_driversBrowse->setText(t("Browse...","اختيار..."));
    m_indexesBrowse->setText(t("Browse...","اختيار..."));
    updateOffline();
    UiLanguage::refresh();
}

QStringList MainWindow::matchingPackages()const{QStringList result;for(const DriverEntry &entry:m_catalog->entries())for(const DriverCandidate &candidate:entry.candidates)if(candidate.valid && candidate.engineToken && !candidate.packageSource.isEmpty() && !result.contains(candidate.packageSource,Qt::CaseInsensitive))result<<candidate.packageSource;return result;}
void MainWindow::createLibraryUpdateSettings(QVBoxLayout *root,QWidget *body){
    QVBoxLayout *rows=shellui::sectionCard(root,QString(),translatedLabel("Driver library updates","تحديثات مكتبة التعريفات","groupTitle",body));
    QWidget *card=rows->parentWidget();card->setObjectName(QStringLiteral("libraryUpdateSettings"));
    const int fieldWidth=250;
    QComboBox *source=new SearchableLanguageCombo(card);source->setObjectName(QStringLiteral("libraryUpdateSource"));source->setFixedWidth(fieldWidth);source->addItem(t("Automatic — detect library","تلقائي — اكتشاف المكتبة"),QStringLiteral("auto"));source->addItem(QStringLiteral("SDI"),QStringLiteral("SDI"));source->addItem(QStringLiteral("SDIO"),QStringLiteral("SDIO"));source->setCurrentIndex(qMax(0,source->findData(m_settings->value(QStringLiteral("updates/source"),QStringLiteral("auto")))));
    shellui::settingRow(rows,QStringLiteral("globe"),translatedLabel("Catalog source","مصدر التحديثات","settingTitle",card),translatedLabel("Choose a source even without an offline library. Scheduled checks read metadata while this application is open; an overdue check runs the next time you open it. Downloads always require your selection.","اختر المصدر حتى بدون مكتبة أوفلاين. الفحص المجدول يجلب بيانات التحديثات أثناء تشغيل البرنامج؛ المواعيد الفائتة تُنفّذ عند فتحه مجددًا. تنزيل الملفات يتطلب اختيارك دائمًا.","subText",card),QList<QWidget*>()<<source);
    QComboBox *mode=new SearchableLanguageCombo(card);mode->setObjectName(QStringLiteral("libraryUpdateSchedule"));mode->setFixedWidth(fieldWidth);mode->addItem(t("Never show update notices","عدم إظهار إشعارات التحديث مطلقًا"),QStringLiteral("never"));mode->addItem(t("Manually","يدويًا"),QStringLiteral("manual"));mode->addItem(t("Whenever the application opens","عند كل تشغيل للبرنامج"),QStringLiteral("startup"));mode->addItem(t("Every number of hours","كل عدد من الساعات"),QStringLiteral("interval"));mode->addItem(t("Every number of launches","كل عدد من مرات التشغيل"),QStringLiteral("launches"));mode->addItem(t("On a specific date and time","في تاريخ ووقت محددين"),QStringLiteral("date"));mode->setCurrentIndex(qMax(0,mode->findData(UpdatePolicy::mode(*m_settings))));
    shellui::settingRow(rows,QStringLiteral("refresh"),translatedLabel("Check schedule","مواعيد الفحص","settingTitle",card),0,QList<QWidget*>()<<mode);
    QLabel *quantityLabel=translatedLabel("Hours between checks","الساعات بين الفحوصات","settingTitle",card);QSpinBox *quantity=new QSpinBox(card);quantity->setObjectName(QStringLiteral("libraryUpdateFrequency"));quantity->setRange(1,720);quantity->setFixedWidth(fieldWidth);quantity->setValue(m_settings->value(QStringLiteral("updates/hours"),24).toInt());
    QWidget *quantityRow=shellui::settingRow(rows,QStringLiteral("sliders"),quantityLabel,0,QList<QWidget*>()<<quantity);
    QDateTimeEdit *date=new QDateTimeEdit(card);date->setObjectName(QStringLiteral("libraryUpdateDate"));date->setCalendarPopup(false);date->setFixedWidth(fieldWidth);date->setDisplayFormat(QStringLiteral("yyyy-MM-dd  HH:mm"));date->setDateTime(m_settings->value(QStringLiteral("updates/date"),QDateTime::currentDateTime().addDays(1)).toDateTime().toLocalTime());
    QWidget *dateRow=shellui::settingRow(rows,QStringLiteral("activity"),translatedLabel("Local date and time","التاريخ والوقت المحليان","settingTitle",card),0,QList<QWidget*>()<<date);
    auto visibility=[this,mode,quantity,quantityLabel,quantityRow,dateRow](){const QString selected=mode->currentData().toString();const bool launches=selected==QStringLiteral("launches"),interval=selected==QStringLiteral("interval");quantityLabel->setText(launches?t("Launches between checks","مرات التشغيل بين الفحوصات"):t("Hours between checks","الساعات بين الفحوصات"));quantityLabel->setProperty("englishCopy",launches?QStringLiteral("Launches between checks"):QStringLiteral("Hours between checks"));quantityLabel->setProperty("arabicCopy",launches?QStringLiteral("مرات التشغيل بين الفحوصات"):QStringLiteral("الساعات بين الفحوصات"));quantity->setMaximum(launches?100:720);quantity->setValue(m_settings->value(launches?QStringLiteral("updates/launches"):QStringLiteral("updates/hours"),launches?3:24).toInt());quantityRow->setVisible(launches || interval);dateRow->setVisible(selected==QStringLiteral("date"));};visibility();connect(mode,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[visibility](int){visibility();});
    QLabel *feedback=translatedLabel("Changes take effect after Apply. Automatic source defaults to SDIO when no library is detected.","التغييرات تُنفّذ بعد تطبيق. المصدر التلقائي يستخدم SDIO عند عدم اكتشاف مكتبة.","subText",card);
    QPushButton *apply=translatedButton("Apply schedule","تطبيق الجدولة","primaryButton",card),*check=translatedButton("Check now","افحص الآن","outlineButton",card);apply->setObjectName(QStringLiteral("applyLibraryUpdateSchedule"));check->setObjectName(QStringLiteral("checkLibraryUpdatesNow"));
    shellui::settingRow(rows,QStringLiteral("check-circle"),translatedLabel("Save the schedule","حفظ الجدولة","settingTitle",card),feedback,QList<QWidget*>()<<check<<apply);
    connect(apply,&QPushButton::clicked,this,[this,source,mode,quantity,date,feedback](){const QString previous=updateLibraryFamily();m_settings->setValue(QStringLiteral("updates/source"),source->currentData());m_settings->setValue(QStringLiteral("updates/mode"),mode->currentData());if(mode->currentData()==QStringLiteral("launches"))m_settings->setValue(QStringLiteral("updates/launches"),quantity->value());else if(mode->currentData()==QStringLiteral("interval"))m_settings->setValue(QStringLiteral("updates/hours"),quantity->value());m_settings->setValue(QStringLiteral("updates/date"),date->dateTime().toUTC());m_settings->sync();feedback->setText(t("Saved. Update results appear on the Drivers home page.","تم الحفظ. نتائج التحديثات تظهر في الصفحة الرئيسية للتعريفات."));if(previous!=updateLibraryFamily()){m_updateSessionChecked=false;m_updateCatalog=OnlinePackages::Catalog();m_updateError.clear();}refreshLibraryNotice();evaluateLibrarySchedule();});
    connect(check,&QPushButton::clicked,this,[this,feedback](){if(m_engine->isBusy() || m_installation->isActive()){projectMessage(this,t("Driver library updates","تحديثات مكتبة التعريفات"),t("Wait for the current operation to finish, then check again.","انتظر انتهاء العملية الحالية ثم أعد الفحص."),false,m_arabic);return;}feedback->setText(t("Opening the download center to check the saved source.","فتح مركز التنزيل لفحص المصدر المحفوظ."));openOnlinePackages(QString(),true);});
}
QString MainWindow::updateLibraryFamily()const{return UpdatePolicy::family(*m_settings,libraryFamily(m_driversPath,resolveIndexDirectory(m_indexesPath,m_driversPath)));}
void MainWindow::evaluateLibrarySchedule(bool startup){
    if(m_demo || !m_updateCheck)return;
    if(m_updateCheck->isRunning() || m_engine->isBusy() || m_installation->isActive()){if(startup)QTimer::singleShot(5000,this,[this](){evaluateLibrarySchedule(true);});return;}
    if(UpdatePolicy::due(*m_settings,updateLibraryFamily(),QDateTime::currentDateTimeUtc(),startup))checkLibraryUpdates();
}
void MainWindow::checkLibraryUpdates(){
    if(m_demo || !m_updateCheck || m_updateCheck->isRunning())return;
    m_updateSessionChecked=true;
    m_updateCheck->checking=true;m_updateCheck->drivers=m_driversPath;m_updateCheck->indexes=resolveIndexDirectory(m_indexesPath,m_driversPath);m_updateCheck->metadataUrl=OnlinePackages::officialMetadataUrl(updateLibraryFamily());m_updateCheck->imported.clear();m_updateCheck->stop.store(false);m_updateError.clear();m_settings->setValue(UpdatePolicy::key(updateLibraryFamily(),"attempt"),QDateTime::currentDateTimeUtc());m_settings->sync();m_drivers->setPackageUpdateStatus(-1,-1,m_updateCheck->metadataUrl.host().contains(QStringLiteral("sdi-tool"))?QStringLiteral("SDI"):QStringLiteral("SDIO"),QString(),true);m_updateCheck->start();
}
void MainWindow::refreshLibraryNotice(){
    const QString mode=UpdatePolicy::mode(*m_settings);const bool allowed=UpdatePolicy::showNotice(mode,m_updateSessionChecked);m_drivers->setPackageUpdatesVisible(allowed);if(!allowed)return;
    const QString family=updateLibraryFamily();const QUrl source=OnlinePackages::officialMetadataUrl(family);const QString displaySource=family==QStringLiteral("SDI")?QStringLiteral("SDI"):QStringLiteral("SDIO");
    if(m_updateCatalog.files.isEmpty() || m_updateCatalogSource!=source){m_drivers->setPackageUpdateStatus(-1,-1,displaySource,m_updateError.isEmpty()?t("Check the official library catalog for new packages and indexes.","افحص كتالوج المكتبة الرسمي للبحث عن حزم وفهارس جديدة."):t("Could not check the catalog. Your offline library is still available; retry when connected.","تعذّر فحص الكتالوج. مكتبتك الأوفلاين ما زالت متاحة؛ أعد المحاولة عند الاتصال."),m_updateCheck && m_updateCheck->isRunning());return;}
    const auto state=OnlinePackages::availability(m_updateCatalog,m_driversPath,resolveIndexDirectory(m_indexesPath,m_driversPath),matchingPackages());int packs=0,indexes=0;for(int i=0;i<state.size();++i)if(state[i].update){if(m_updateCatalog.files[i].kind==OnlinePackages::Driver)++packs;else if(m_updateCatalog.files[i].kind==OnlinePackages::Index)++indexes;}
    m_drivers->setPackageUpdateStatus(packs,indexes,displaySource,m_updateError.isEmpty()?QString():t("Could not refresh. Showing the last catalog from this session.","تعذّر التحديث؛ تُعرض آخر قائمة من هذه الجلسة."),m_updateCheck && m_updateCheck->isRunning());
}
void MainWindow::openOnlinePackages(const QString &package,bool forceRefresh){
    if(m_demo || m_engine->isBusy() || m_installation->isActive())return;
    QStringList needed=matchingPackages();if(!package.isEmpty() && !needed.contains(package,Qt::CaseInsensitive))needed<<package;
    OnlineDialog dialog(m_driversPath,resolveIndexDirectory(m_indexesPath,m_driversPath),needed,m_arabic,this);
    dialog.setCatalogSource(OnlinePackages::officialMetadataUrl(updateLibraryFamily()));
    if(!forceRefresh && !m_updateCatalog.files.isEmpty() && m_updateCatalogSource==dialog.catalogSource())dialog.setCatalog(m_updateCatalog);else dialog.refreshCatalog();dialog.exec();
    if(!dialog.catalog().files.isEmpty() && dialog.catalogSource()==OnlinePackages::officialMetadataUrl(updateLibraryFamily())){m_updateCatalog=dialog.catalog();m_updateCatalogSource=dialog.catalogSource();m_updateError.clear();if(dialog.catalogCheckedAt().isValid()){m_updateSessionChecked=true;UpdatePolicy::succeeded(*m_settings,updateLibraryFamily(),dialog.catalogCheckedAt());}}
    if(!dialog.lastError().isEmpty()){m_lastEngineError=dialog.lastError();if(dialog.catalogSource()==OnlinePackages::officialMetadataUrl(updateLibraryFamily()))m_updateError=dialog.lastError();}refreshLibraryNotice();
    if(dialog.filesChanged()){
        m_catalog->invalidateNative();updateOffline();
        m_drivers->setStatus(t("Refreshing matches after downloading packages...","تحديث المطابقة بعد تنزيل الحزم..."));beginScan();
    }
}
