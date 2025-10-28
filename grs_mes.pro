QT       += core gui
win32:LIBS += -lws2_32

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    3rdparty/libmodbus/src/modbus-data.c \
    3rdparty/libmodbus/src/modbus-rtu.c \
    3rdparty/libmodbus/src/modbus-tcp.c \
    3rdparty/libmodbus/src/modbus.c \
    3rdparty/tinyxml2/tinyxml2.cpp \
    main.cpp \
    modbus_poll/modbus_poll.cpp \
    modbus_tcp_usr/modbus_tcp_usr.cpp

HEADERS += \
    3rdparty/libmodbus/src/config.h \
    3rdparty/libmodbus/src/modbus-private.h \
    3rdparty/libmodbus/src/modbus-rtu-private.h \
    3rdparty/libmodbus/src/modbus-rtu.h \
    3rdparty/libmodbus/src/modbus-tcp-private.h \
    3rdparty/libmodbus/src/modbus-tcp.h \
    3rdparty/libmodbus/src/modbus-version.h \
    3rdparty/libmodbus/src/modbus-version.h \
    3rdparty/libmodbus/src/modbus.h \
    3rdparty/tinyxml2/tinyxml2.h \
    modbus_poll/modbus_poll.h \
    modbus_tcp_usr/modbus_tcp_usr.h

FORMS += \
    modbus_poll/modbus_poll.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc

RC_FILE = windows_icon.rc


