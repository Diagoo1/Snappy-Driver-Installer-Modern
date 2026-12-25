#ifndef SDIOMODERN_DRIVER_ROW_DELEGATE_H
#define SDIOMODERN_DRIVER_ROW_DELEGATE_H

#include <QStyledItemDelegate>

// More generous two-line rows and native vector star ratings (demo only).
// Item data comes from DriverCatalog; this delegate never decides which driver is safe.
class DriverRowDelegate : public QStyledItemDelegate
{
public:
    // The room above the card of each device type.
    enum {CardGap=12};
    explicit DriverRowDelegate(QObject *parent=0);
    void paint(QPainter *painter,const QStyleOptionViewItem &option,
               const QModelIndex &index) const Q_DECL_OVERRIDE;
};

#endif
