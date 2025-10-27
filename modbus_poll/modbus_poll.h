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
#define DO_NUM (80)

enum _AXIS {
    AXIS_Y,
    AXIS_MX,
    AXIS_MZ,
    AXIS_SX,
    AXIS_SZ,
    AXIS_NUM,
};

enum class MB_DATA_TYPE : int {
    INT16,
    UINT16,
    INT32,
    UINT32,
    INT64,
    UINT64,
    FLOAT32,
    DOUBLE64,
    STRING,
};

enum UI_TYPE {
    UI_NONE,
    UI_LCD_NUM,
    UI_LABEL,
};

struct RegData
{
    double axisPos[AXIS_NUM];
    double axisRpm[AXIS_NUM];
    double axisAcc[AXIS_NUM];
    double axisLoad[AXIS_NUM];
    uint32_t axisErr[AXIS_NUM];

    int ctrlSta;
    int workMode;

    float takeOutTime;
    float moldingTime;
    float timePeriod;
    float predProdNum;
    float rejectNum;
    float takeOutTimes;

    int orgModeSpd;
    int manualModeSpd;
    int autoModeSpd;
};

struct MbAdsInfo {
    MB_DATA_TYPE dataType;
    void *dataPtr; 
    UI_TYPE uiType; 
    void *uiPtr;

    MbAdsInfo(MB_DATA_TYPE _dataType, void *_dataPtr, UI_TYPE _uiType, void *_uiPtr) 
    : dataType(_dataType), dataPtr(_dataPtr), uiType(_uiType), uiPtr(_uiPtr) {}
};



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
    std::vector<QPushButton *> pb_DOVec;
    RegData regData;

    //          地址      数据类型
    std::map<uint16_t, MbAdsInfo> inputRegMap;
    std::map<uint16_t, MbAdsInfo> regMap;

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
