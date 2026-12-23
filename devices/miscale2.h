#ifndef DEVICES_MISCALE2_H
#define DEVICES_MISCALE2_H

#include "device.h"

class MiScale2 : public DeviceObject
{

public:

    MiScale2(const QString &address, const QString &name, QMap <QString, QVariant> &exposeOptions) : DeviceObject(address, name, exposeOptions)
    {
        m_type = "miscale2";
        m_passive = true;
        m_options.insert("impedance", QMap <QString, QVariant> {{"type", "sensor"}, {"state", "measurement"}, {"unit", "Ω"}});
    }

    bool parseData(const QString &uuid, const QByteArray &data) override;

};

#endif
