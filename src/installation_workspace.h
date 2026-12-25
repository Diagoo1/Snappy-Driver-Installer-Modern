#ifndef SDIOMODERN_INSTALLATION_WORKSPACE_H
#define SDIOMODERN_INSTALLATION_WORKSPACE_H
#include <QWidget>
#include <QStringList>
#include <QVector>
#include <QElapsedTimer>
#include "../native/origin_api.h"
class QLabel;
class QProgressBar;
class QTreeWidget;
class QTreeWidgetItem;
class QPushButton;
class QTimer;
bool confirmDriverInstallation(QWidget *parent,const QStringList &drivers,bool restore,bool alternative,bool reboot,bool administrator,bool arabic,bool reinstall=false,bool backup=false);

// Separate explicit demo and native-event paths. Real progress is never timer-generated.
class InstallationWorkspace : public QWidget
{
    Q_OBJECT
public:
    explicit InstallationWorkspace(QWidget *parent=0);
    void setArabic(bool arabic);
    void setAvailability(bool canInstall,bool demo);
    void beginDemo(const QStringList &drivers,bool restorePoint,bool rebootAfter);
    bool isActive() const {return m_active;}
    void stopDemo();
    bool isLive() const { return m_live; }
    void beginNative(const QStringList &names,const QStringList &ids,bool restore);
    void applyNativeEvent(const sdiomodern::Event &event);
    void finishNative(const sdiomodern::InstallReport &report);
    void failNative(const QString &reason);
    void offerDriverRestore(bool available);
    // The words of the lit card stand on the frame colour, which changes with the look.
    void restyle();

signals:
    void backRequested();
    void stopRequested();
    void activeChanged(bool active);
    void simulationFinished(bool rebootRequested);
    void systemProtectionRequested();
    void driverRestoreRequested();

private slots:
    void step();

private:
    void updateProgress();
    void nameSteps();
    void showStage(int current,bool finished=false,int failed=-1);
    void showOutcome(bool good);
    void fitQueue();
    QWidget *m_hero,*m_art,*m_after;
    QVector<QWidget*> m_steps;
    void startTiming();
    void stopTiming();
    void updateTimes();
    void timeRow(QTreeWidgetItem *row,bool running);
    QElapsedTimer m_clock;
    QTimer *m_clockTimer;
    qint64 m_duration;
    bool m_clockRunning;
    QLabel *m_elapsed;
    bool m_arabic,m_active,m_reboot,m_hasRestore,m_live;
    int m_percent;
    int m_currentStage;
    QTimer *m_timer;
    QStringList m_items;
    QLabel *m_title,*m_summary,*m_stage,*m_tip,*m_complete,*m_badge;
    QProgressBar *m_progress;
    QTreeWidget *m_queue;
    QPushButton *m_back,*m_stop,*m_restoreHelp,*m_driverRestore;
};
#endif
