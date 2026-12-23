#include "miscale2.h"

// Xiaomi Mi Body Composition Scale 2 (XMTZC05HM), service data 0x181B, 13 bytes:
//
//   [0]      unit: 0x03 - lb, otherwise kg
//   [1]      flags: 0x02 - impedance present, 0x20 - weight stabilized, 0x80 - person stepped off
//   [2..8]   measurement time (year LE16, month, day, hour, minute, second)
//   [9..10]  impedance, Ohm (LE16)
//   [11..12] weight (LE16): kg = value / 200, lb = value / 100

bool MiScale2::parseData(const QString &uuid, const QByteArray &data)
{
    const Endpoint &endpoint = m_endpoints.value(DEFAULT_ENDPOINT);
    quint8 unit, flags;
    int impedance = 0;
    double weight;
    bool update = false;

    if (uuid != SERVICE_UUID_MISCALE2 || data.length() != 13)
        return false;

    unit = static_cast <quint8> (data.at(0));
    flags = static_cast <quint8> (data.at(1));

    if (!(flags & 0x20) || (flags & 0x80))
        return false;

    weight = static_cast <quint8> (data.at(11)) | static_cast <quint8> (data.at(12)) << 8;

    if (weight == 0)
        return false;

    weight = unit == 0x03 ? weight / 100 * 0.45359237 : weight / 200;
    weight = qRound(weight * 100) / 100.0;

    if (flags & 0x02)
    {
        impedance = static_cast <quint8> (data.at(9)) | static_cast <quint8> (data.at(10)) << 8;

        if (impedance == 0xFFFF)
            impedance = 0;
    }

    if (addExpose("weight"))
        update = true;

    if (addExpose("impedance"))
        update = true;

    if (update)
        emit deviceUpdated(this);

    if (endpoint->properties().value("weight") == weight && endpoint->properties().value("impedance") == impedance)
        return false;

    endpoint->properties().insert("weight", weight);
    endpoint->properties().insert("impedance", impedance);
    emit endpointUpdated(this);
    return true;
}
