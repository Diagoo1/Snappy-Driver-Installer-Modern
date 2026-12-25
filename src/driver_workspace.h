#ifndef SDIOMODERN_DRIVER_WORKSPACE_H
#define SDIOMODERN_DRIVER_WORKSPACE_H

#include <QWidget>
#include <QElapsedTimer>
#include <QVector>
#include <QMap>
#include <QStringList>
#include "device_types.h"

class DriverCatalog;
struct DriverCandidate;
class QTreeWidget;
class QTreeWidgetItem;
class QLabel;
class QLineEdit;
class QPushButton;
class QCheckBox;
class QToolButton;
class PremiumPopover;
class ToggleSwitch;
class GradientButton;
class QResizeEvent;
class QTimer;

class DriverWorkspace : public QWidget
{
    Q_OBJECT
public:
    explicit DriverWorkspace(DriverCatalog *catalog, QWidget *parent = 0);
    void setArabic(bool arabic);
    void applyOriginLanguage(const QString &directory,const QString &code);
    void setDark(bool dark);
    void setDemo(bool demo);
    void setBusy(bool busy);
    void setAnimations(bool enabled);
    void setStatus(const QString &text);
    void showEntry(int row);
    int selectedDrivers() const;
    // Devices with a recommended version that is in the library, and the kinds of devices found.
    int recommendedDrivers() const;
    QStringList deviceFamilies() const;
    int selectedItems() const;
    QStringList selectedNames() const;
    bool createRestorePoint() const;
    bool backupDrivers() const;
    bool rebootAfter() const;
    void openInstallOptions();
    void setInstallationPreferences(bool restorePoint,bool rebootAfter,bool backupDrivers=true);
    void applyLegacyDisplay(int filters,bool expert,bool packageNames);
    void setPackageUpdatesVisible(bool allowed){m_packageAllowed=allowed;refreshPackageNotice();}
    void setPackageUpdateStatus(int packages,int indexes,const QString &source,const QString &message=QString(),bool checking=false);

signals:
    void scanRequested();
    void installationRequested();
    void snapshotRequested();
    void extractRequested();
    void packageDownloadRequested(const QString &package);
    void candidateExtractionRequested(int row,int candidate);
    void infViewRequested(int row,int candidate,bool locate);
    void optionsRequested();
    void packageUpdatesRequested();
    void packageUpdateCheckRequested();

protected:
    void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE;
    bool event(QEvent *event) Q_DECL_OVERRIDE;
    void fitCommands();

private slots:
    void rebuild();
    void populateCandidates(QTreeWidgetItem *item);
    void handleClick(QTreeWidgetItem *item,int column);
    void handleChanged(QTreeWidgetItem *item,int column);
    void showItemDetails(QTreeWidgetItem *item,int column);
    void updateCount();

private:
    void showActions(QTreeWidgetItem *item,const QPoint &position);
    bool matchesFilters(int index) const;
    bool matchesCandidate(const DriverCandidate &candidate) const;
    void buildFilterMenu();
    void adjustColumns();
    void refreshCopy();
    void updateDemoNotice();
    int rowOf(QTreeWidgetItem *item) const;
    DriverCatalog *m_catalog;
    bool m_arabic,m_dark,m_busy,m_demo,m_rebuilding;
    int m_clickRow,m_clickCandidate,m_clickPriorChoice;bool m_clickPriorChecked;QElapsedTimer m_clickTime;
    QString m_originLocale;
    void showView(int view);
    QString categoryOf(int row) const;
    void fillKinds(const QMap<QString,int> &counts);
    void fitTree();
    class QScrollArea *m_page=0;
    class QVBoxLayout *m_kindPlace=0;
    QWidget *m_views=0,*m_viewPanel=0,*m_dock=0,*m_reinstallNotice;
    QVector<class QAbstractButton*> m_viewChips;
    QString m_kind,m_kindSignature;
    QLabel *m_reinstallText;
    QTimer *m_reinstallTimer;
    QString m_reinstallSignature;
    QLabel *m_title,*m_subtitle,*m_info,*m_stats,*m_listTitle;
    QLabel *m_selectedNumber,*m_selectedNote;
    QTreeWidget *m_tree;
    QLineEdit *m_search;
    QTimer *m_searchDebounce,*m_catalogRefresh;
    GradientButton *m_install;
    QPushButton *m_scan,*m_all,*m_none;
    QCheckBox *m_restore,*m_backup,*m_reboot,*m_onlyProblems,*m_expert,*m_showIgnored,*m_filterVersions,*m_smartView;
    ToggleSwitch *m_showInstalled,*m_showMore;
    QLabel *m_installedLabel,*m_moreLabel;
    QToolButton *m_filters,*m_viewOptions=0,*m_installOptions=0;
    PremiumPopover *m_filterPopup,*m_installPopup;
    QLabel *m_filterViewHeading,*m_filterFoundHeading,*m_filterAbsentHeading,*m_installHeading;
    QPushButton *m_filterReset;
    QWidget *m_packageNotice;
    QLabel *m_packageTitle,*m_packageDetail;
    QPushButton *m_packageBrowse,*m_packageCheck;
    int m_packageCount=-1,m_packageIndexes=-1;
    QString m_packageSource,m_packageMessage;
    bool m_packageChecking=false,m_packageAllowed=true;
    void refreshPackageNotice();
    QVector<QCheckBox*> m_matchFilters;
};

#endif
