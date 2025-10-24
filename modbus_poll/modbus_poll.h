#ifndef MODBUS_POLL_H
#define MODBUS_POLL_H

#include <QMainWindow>
#include <thread>

#include "3rdparty/libmodbus/src/modbus.h"

#define MODBUS_BITS_NB              (0x01FF) // 输出线圈(uint8_t)个数
#define MODBUS_INPUT_BITS_NB        (0x01FF) // 输入线圈(uint8_t)个数
#define MODBUS_REGISTERS_NB         (0x01FF) // 保持寄存器(uint16_t)个数
#define MODBUS_INPUT_REGISTERS_NB   (0x01FF) // 输入寄存器(uint16_t)个数

#define MODBUS_TCP_IP_SRV_PORT      (502)    // 端口号
#define MODBUS_STRING_ADDRESS_LENGTH (4)     // 字符串地址占用长度 (字节数 = 长度 * 2)

QT_BEGIN_NAMESPACE
namespace Ui {
class modbusPoll;
}
QT_END_NAMESPACE

class modbusPoll : public QMainWindow
{
    Q_OBJECT

public:
    modbusPoll(QWidget *parent = nullptr);
    ~modbusPoll();

private:
    Ui::modbusPoll *ui;

    std::thread *modbusPollProcess;
};
#endif // MODBUS_POLL_H
