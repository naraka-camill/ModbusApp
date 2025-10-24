#ifndef MODBUS_POLL_H
#define MODBUS_POLL_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <thread>
#include <QResizeEvent>
#include <QRect>
#include <QWidget>
#include <QList>
#include <QMap>
#include <QTimer>

#include "modbus_tcp_usr/modbus_tcp_usr.h"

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
    modbus_mapping_t *mbPtr;
    int prevTcpSta = MODBUS_TCP_STA_UNKNOW;

    QLabel *labAppSta;
    QLabel *labTcpSta;

    int init();
    int showDefaultUi();
    int connectInit();
    void update();
    void updateTcpSta();
};
#endif // MODBUS_POLL_H
