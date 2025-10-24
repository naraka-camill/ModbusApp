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
    modbus_poll/modbus_poll.cpp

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
    modbus_poll/modbus_poll.h

FORMS += \
    modbus_poll/modbus_poll.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    3rdparty/libmodbus/.appveyor.yml \
    3rdparty/libmodbus/.clabot \
    3rdparty/libmodbus/.clang-format \
    3rdparty/libmodbus/.editorconfig \
    3rdparty/libmodbus/.github/FUNDING.yml \
    3rdparty/libmodbus/.github/workflows/build.yml \
    3rdparty/libmodbus/.gitignore \
    3rdparty/libmodbus/AUTHORS \
    3rdparty/libmodbus/CODE_OF_CONDUCT.md \
    3rdparty/libmodbus/CONTRIBUTING.md \
    3rdparty/libmodbus/COPYING.LESSER \
    3rdparty/libmodbus/ISSUE_TEMPLATE.md \
    3rdparty/libmodbus/NEWS \
    3rdparty/libmodbus/README.md \
    3rdparty/libmodbus/SECURITY.md \
    3rdparty/libmodbus/autogen.sh \
    3rdparty/libmodbus/configure.ac \
    3rdparty/libmodbus/cp2host.sh \
    3rdparty/libmodbus/docs/assets/client-sensors.excalidraw \
    3rdparty/libmodbus/docs/assets/client-sensors.webp \
    3rdparty/libmodbus/docs/assets/server-grafana.excalidraw \
    3rdparty/libmodbus/docs/assets/server-grafana.webp \
    3rdparty/libmodbus/docs/index.md \
    3rdparty/libmodbus/docs/modbus_close.md \
    3rdparty/libmodbus/docs/modbus_connect.md \
    3rdparty/libmodbus/docs/modbus_disable_quirks.md \
    3rdparty/libmodbus/docs/modbus_enable_quirks.md \
    3rdparty/libmodbus/docs/modbus_flush.md \
    3rdparty/libmodbus/docs/modbus_free.md \
    3rdparty/libmodbus/docs/modbus_get_byte_from_bits.md \
    3rdparty/libmodbus/docs/modbus_get_byte_timeout.md \
    3rdparty/libmodbus/docs/modbus_get_float.md \
    3rdparty/libmodbus/docs/modbus_get_float_abcd.md \
    3rdparty/libmodbus/docs/modbus_get_float_badc.md \
    3rdparty/libmodbus/docs/modbus_get_float_cdab.md \
    3rdparty/libmodbus/docs/modbus_get_float_dcba.md \
    3rdparty/libmodbus/docs/modbus_get_header_length.md \
    3rdparty/libmodbus/docs/modbus_get_indication_timeout.md \
    3rdparty/libmodbus/docs/modbus_get_response_timeout.md \
    3rdparty/libmodbus/docs/modbus_get_slave.md \
    3rdparty/libmodbus/docs/modbus_get_socket.md \
    3rdparty/libmodbus/docs/modbus_mapping_free.md \
    3rdparty/libmodbus/docs/modbus_mapping_new.md \
    3rdparty/libmodbus/docs/modbus_mapping_new_start_address.md \
    3rdparty/libmodbus/docs/modbus_mask_write_register.md \
    3rdparty/libmodbus/docs/modbus_new_rtu.md \
    3rdparty/libmodbus/docs/modbus_new_tcp.md \
    3rdparty/libmodbus/docs/modbus_new_tcp_pi.md \
    3rdparty/libmodbus/docs/modbus_read_bits.md \
    3rdparty/libmodbus/docs/modbus_read_input_bits.md \
    3rdparty/libmodbus/docs/modbus_read_input_registers.md \
    3rdparty/libmodbus/docs/modbus_read_registers.md \
    3rdparty/libmodbus/docs/modbus_receive.md \
    3rdparty/libmodbus/docs/modbus_receive_confirmation.md \
    3rdparty/libmodbus/docs/modbus_reply.md \
    3rdparty/libmodbus/docs/modbus_reply_exception.md \
    3rdparty/libmodbus/docs/modbus_report_slave_id.md \
    3rdparty/libmodbus/docs/modbus_rtu_get_rts.md \
    3rdparty/libmodbus/docs/modbus_rtu_get_rts_delay.md \
    3rdparty/libmodbus/docs/modbus_rtu_get_serial_mode.md \
    3rdparty/libmodbus/docs/modbus_rtu_set_custom_rts.md \
    3rdparty/libmodbus/docs/modbus_rtu_set_rts.md \
    3rdparty/libmodbus/docs/modbus_rtu_set_rts_delay.md \
    3rdparty/libmodbus/docs/modbus_rtu_set_serial_mode.md \
    3rdparty/libmodbus/docs/modbus_send_raw_request.md \
    3rdparty/libmodbus/docs/modbus_send_raw_request_tid.md \
    3rdparty/libmodbus/docs/modbus_set_bits_from_byte.md \
    3rdparty/libmodbus/docs/modbus_set_bits_from_bytes.md \
    3rdparty/libmodbus/docs/modbus_set_byte_timeout.md \
    3rdparty/libmodbus/docs/modbus_set_debug.md \
    3rdparty/libmodbus/docs/modbus_set_error_recovery.md \
    3rdparty/libmodbus/docs/modbus_set_float.md \
    3rdparty/libmodbus/docs/modbus_set_float_abcd.md \
    3rdparty/libmodbus/docs/modbus_set_float_badc.md \
    3rdparty/libmodbus/docs/modbus_set_float_cdab.md \
    3rdparty/libmodbus/docs/modbus_set_float_dcba.md \
    3rdparty/libmodbus/docs/modbus_set_indication_timeout.md \
    3rdparty/libmodbus/docs/modbus_set_response_timeout.md \
    3rdparty/libmodbus/docs/modbus_set_slave.md \
    3rdparty/libmodbus/docs/modbus_set_socket.md \
    3rdparty/libmodbus/docs/modbus_strerror.md \
    3rdparty/libmodbus/docs/modbus_tcp_accept.md \
    3rdparty/libmodbus/docs/modbus_tcp_listen.md \
    3rdparty/libmodbus/docs/modbus_tcp_pi_accept.md \
    3rdparty/libmodbus/docs/modbus_tcp_pi_listen.md \
    3rdparty/libmodbus/docs/modbus_write_and_read_registers.md \
    3rdparty/libmodbus/docs/modbus_write_bit.md \
    3rdparty/libmodbus/docs/modbus_write_bits.md \
    3rdparty/libmodbus/docs/modbus_write_register.md \
    3rdparty/libmodbus/docs/modbus_write_registers.md \
    3rdparty/libmodbus/libmodbus.pc.in \
    3rdparty/libmodbus/m4/.gitignore \
    3rdparty/libmodbus/mkdocs.yml \
    3rdparty/libmodbus/src/modbus-version.h.in \
    3rdparty/libmodbus/src/win32/Make-tests \
    3rdparty/libmodbus/src/win32/README.md \
    3rdparty/libmodbus/src/win32/config.h.win32 \
    3rdparty/libmodbus/src/win32/configure.js \
    3rdparty/libmodbus/src/win32/modbus-9.sln \
    3rdparty/libmodbus/src/win32/modbus.dll.manifest.in \
    3rdparty/libmodbus/src/win32/modbus.vcproj \
    3rdparty/libmodbus/target_zynq_linux/lib/libmodbus.a \
    3rdparty/libmodbus/target_zynq_linux/share/doc/libmodbus/AUTHORS \
    3rdparty/libmodbus/target_zynq_linux/share/doc/libmodbus/NEWS \
    3rdparty/libmodbus/target_zynq_linux/share/doc/libmodbus/README.md \
    3rdparty/libmodbus/tests/LICENSE \
    3rdparty/libmodbus/tests/README.md \
    3rdparty/libmodbus/tests/unit-test.h.in \
    3rdparty/libmodbus/tests/unit-tests.sh
