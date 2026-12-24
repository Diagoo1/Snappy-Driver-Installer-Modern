#ifndef SDIO_DRIVER_RESTORE_DIALOG_H
#define SDIO_DRIVER_RESTORE_DIALOG_H
#include "driver_backup.h"
class QWidget;
// Lists the saved drivers. True means the user chose one and confirmed it;
// nothing is installed by the dialog itself.
bool chooseDriverRestore(QWidget *parent,const QString &root,bool administrator,DriverBackup::Record *chosen);
#endif
