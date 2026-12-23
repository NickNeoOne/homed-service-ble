include(../homed-common/homed-common.pri)
include(../homed-common/homed-endpoint.pri)
include(../homed-common/homed-parser.pri)

HEADERS += \
    adapter.h \
    ble.h \
    controller.h \
    device.h \
    devices/bthome.h \
    devices/miscale.h \
    devices/miscale2.h

SOURCES += \
    adapter.cpp \
    ble.cpp \
    controller.cpp \
    device.cpp \
    devices/bthome.cpp \
    devices/miscale.cpp \
    devices/miscale2.cpp

QT += dbus
