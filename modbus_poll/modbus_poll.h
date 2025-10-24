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
#include <vector>

#include "modbus_tcp_usr/modbus_tcp_usr.h"


#define DI_NUM (84)
#define DO_NUM (99)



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
    modbus_mapping_t *mbPtr = nullptr;
    int prevTcpSta = MODBUS_TCP_STA_UNKNOW;

    QLabel *labAppSta;
    QLabel *labTcpSta;

    std::vector<QLabel *> lb_DIVec;
    std::vector<QLabel *> lb_DOVec;

    int init();
    int initUICache();
    int showDefaultUi();
    int connectInit();
    void update();
    void updateTcpSta();
    void updateDISta();
    void updateDOSta();
    void updateInputReg();
    void updateReg();
};
#endif // MODBUS_POLL_H
