#include "driver_restore_dialog.h"
#include "appearance.h"
#include "ui_language.h"
#include "theme.h"
#include <QDesktopServices>
#include <QDir>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QUrl>
#include <QVBoxLayout>
#include <stdexcept>

static QString t(const char *en,const char *ar){return UiLanguage::text(QString::fromUtf8(en),QString::fromUtf8(ar));}
static QString isolated(const QString &value){return QChar(0x202a)+value+QChar(0x202c);} // Qt 5.6 reverses digits inside the newer isolate marks
static QString version(const QString &value){return value.isEmpty()?t("unknown version","إصدار غير معروف"):isolated(value);}
static QString stateText(const QString &state){
    if(state==QStringLiteral("restored"))return t("Restored","تم الاسترجاع");
    if(state==QStringLiteral("failed"))return t("New driver was not installed","التعريف الجديد لم يُثبّت");
    if(state==QStringLiteral("installed"))return t("Replaced","تم استبداله");
    return t("Result not recorded","النتيجة غير مسجلة");
}
bool chooseDriverRestore(QWidget *parent,const QString &root,bool administrator,DriverBackup::Record *chosen){
    RoundedDialog dialog(parent);dialog.setObjectName(QStringLiteral("driverRestoreDialog"));dialog.setLayoutDirection(UiLanguage::isRtl()?Qt::RightToLeft:Qt::LeftToRight);dialog.resize(680,540);
    QVBoxLayout *layout=new QVBoxLayout(&dialog);layout->setContentsMargins(0,0,0,18);layout->addWidget(new DialogHeader(t("Restore a previous driver","استرجاع تعريف سابق"),QStringLiteral("restore"),&dialog,UiLanguage::isRtl()));
    QVBoxLayout *body=new QVBoxLayout;body->setContentsMargins(24,12,24,0);body->setSpacing(14);layout->addLayout(body,1);
    QLabel *intro=new QLabel(administrator?t("Each driver was saved before it was replaced. Choose the one to install again.","كل تعريف محفوظ هنا من قبل استبداله. اختر التعريف المطلوب تثبيته من جديد."):
        t("Each driver was saved before it was replaced. Restoring one needs administrator access, so the app will reopen first.","كل تعريف محفوظ هنا من قبل استبداله. الاسترجاع يحتاج صلاحيات المسؤول، لذلك سيعاد فتح البرنامج أولًا."),&dialog);
    intro->setObjectName(QStringLiteral("driverRestoreIntro"));intro->setWordWrap(true);const QString ink=QStringLiteral("color:%1;background:transparent;").arg(Theme::color("text",Theme::isDark(parent?parent:&dialog)).name());intro->setStyleSheet(ink);body->addWidget(intro);
    QListWidget *view=new QListWidget(&dialog);view->setObjectName(QStringLiteral("installConsentList"));view->setProperty("driverRestoreList",true);view->setWordWrap(true);body->addWidget(view,1);
    QLabel *empty=new QLabel(t("No saved drivers yet. They appear here after the first installation.","لا توجد تعريفات محفوظة بعد. ستظهر هنا بعد أول تثبيت."),&dialog);empty->setObjectName(QStringLiteral("driverRestoreEmpty"));empty->setAlignment(Qt::AlignCenter);empty->setWordWrap(true);empty->setStyleSheet(ink);body->addWidget(empty,1);
    QHBoxLayout *actions=new QHBoxLayout;ActionButton *folder=new ActionButton(t("Open folder","فتح المجلد"),&dialog),*remove=new ActionButton(t("Delete copy","حذف النسخة"),&dialog),*close=new ActionButton(t("Close","إغلاق"),&dialog);
    ActionButton *restore=new ActionButton(administrator?t("Restore this driver","استرجاع هذا التعريف"):t("Restart as administrator","إعادة الفتح كمسؤول"),&dialog);
    folder->setObjectName(QStringLiteral("driverRestoreFolder"));remove->setObjectName(QStringLiteral("driverRestoreDelete"));close->setObjectName(QStringLiteral("driverRestoreClose"));restore->setObjectName(QStringLiteral("primaryButton"));
    actions->addWidget(folder);actions->addWidget(remove);actions->addStretch();actions->addWidget(close);actions->addWidget(restore);body->addLayout(actions);
    QVector<DriverBackup::Record> records;
    auto enable=[&]{const bool selected=view->currentRow()>=0;restore->setEnabled(selected);remove->setEnabled(selected);};
    auto reload=[&]{
        records=DriverBackup::list(root);view->clear();
        for(const DriverBackup::Record &r:records){
            const QString size=r.package.isEmpty()?t("supplied by Windows","مرفق مع ويندوز"):isolated(QStringLiteral("%1 MB").arg(r.bytes/1048576.,0,'f',1));
            QListWidgetItem *row=new QListWidgetItem(isolated(r.deviceName)+QStringLiteral(" · ")+stateText(r.state)+QLatin1Char('\n')+t("Version %1 · saved %2 · %3","الإصدار %1 · حُفظ %2 · %3").arg(version(r.previousVersion),isolated(r.created.toLocalTime().toString(QLatin1String("yyyy-MM-dd HH:mm"))),size),view);
            row->setToolTip(r.previousProvider);row->setSizeHint(QSize(0,view->fontMetrics().lineSpacing()*2+30));
        }
        view->setVisible(!records.isEmpty());empty->setVisible(records.isEmpty());folder->setEnabled(QDir(root).exists());if(!records.isEmpty())view->setCurrentRow(0);enable();
    };
    QObject::connect(view,&QListWidget::currentRowChanged,&dialog,[&](int){enable();});
    QObject::connect(close,&QPushButton::clicked,&dialog,&QDialog::reject);
    QObject::connect(folder,&QPushButton::clicked,&dialog,[&]{QDesktopServices::openUrl(QUrl::fromLocalFile(root));});
    QObject::connect(remove,&QPushButton::clicked,&dialog,[&]{
        const int row=view->currentRow();if(row<0 || row>=records.size())return;const DriverBackup::Record r=records.at(row);
        if(!projectMessage(&dialog,t("Delete saved driver","حذف تعريف محفوظ"),t("Permanently delete the saved copy of version %1 for %2? You will not be able to restore it from here. The driver in use is not affected.","حذف النسخة المحفوظة من الإصدار %1 للجهاز %2 نهائيًا؟ لن يمكن استرجاعها من هنا. التعريف المستخدم حاليًا لن يتأثر.").arg(version(r.previousVersion),isolated(r.deviceName)),true,UiLanguage::isRtl()))return;
        try{DriverBackup::remove(r,root);}catch(const std::exception &e){projectMessage(&dialog,t("Delete saved driver","حذف تعريف محفوظ"),UiLanguage::text(QString::fromUtf8(e.what())),false,UiLanguage::isRtl());}
        reload();
    });
    QObject::connect(restore,&QPushButton::clicked,&dialog,[&]{
        const int row=view->currentRow();if(row<0 || row>=records.size())return;const DriverBackup::Record r=records.at(row);
        if(administrator && !projectMessage(&dialog,t("Restore a previous driver","استرجاع تعريف سابق"),t("Install version %1 again for %2? Windows will replace the current driver, and the screen, sound or network may stop briefly.","تثبيت الإصدار %1 من جديد للجهاز %2؟ سيستبدل ويندوز التعريف الحالي، وقد تتوقف الشاشة أو الصوت أو الشبكة لحظات.").arg(version(r.previousVersion),isolated(r.deviceName)),true,UiLanguage::isRtl()))return;
        *chosen=r;dialog.accept();
    });
    reload();return dialog.exec()==QDialog::Accepted;
}
