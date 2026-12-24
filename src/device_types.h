#ifndef SDIOMODERN_DEVICE_TYPES_H
#define SDIOMODERN_DEVICE_TYPES_H

#include <QString>
#include <QVector>
#include <QMetaType>

// Read-only inventory. A PnP problem is NOT automatically an available driver update.
struct DeviceInfo
{
    QString name;
    QString manufacturer;
    QString deviceClass;        // may be translated by Windows
    QString setupClass;         // never translated; empty when unknown
    QString instanceId;
    QString hardwareId;
    QString driverVersion;
    bool hasProblem;
    unsigned int problemCode;

    DeviceInfo() : hasProblem(false), problemCode(0) {}
    QString classKey() const { return setupClass.isEmpty() ? deviceClass : deviceClass + QLatin1Char(' ') + setupClass; }
};

Q_DECLARE_METATYPE(DeviceInfo)
Q_DECLARE_METATYPE(QVector<DeviceInfo>)

#endif
