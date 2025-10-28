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
#include <QLCDNumber>
#include <QTextBrowser>
#include <vector>

#include "modbus_tcp_usr/modbus_tcp_usr.h"


#define DI_NUM (84)
#define DO_NUM (80)

#define BIT_MASK(offset) (1 << (offset))
#define Util_setBit(val, offset) ((val) | BIT_MASK(offset))
#define Util_clrBit(val, offset) ((val) & (~BIT_MASK(offset)))
#define Util_isBitSet(val, offset) (((val) & BIT_MASK(offset)) != 0)
#define Util_isBitNotSet(val, offset) (!Util_isBitSet((val), (offset)))

enum CTRL_STATE : int {
    POWER_AGAIN = -6, // 需断电并【等待30秒】再上电
    NOT_CONN = -5,    // 未连接控制器
    INIT_FAIL = -4,   // 初始化失败
    MUST_REBOOT = -3, // 须重启
    SERVO_ERR = -2,   // 伺服错误
    EMERG_STOP = -1,  // 急停
    NOT_INIT = 0,     // 未初始化
    READY,            // 待机
    AUTO_ZC_RUN,      // 自动原点复归运行中
    MPG_CTRL_RUN,     // 手轮控制运行中
    MANUAL_CTRL_RUN,  // 手动控制运行中
    AUTO_CTRL_RUN,    // 自动运转运行中
};

enum WORK_MODE : int {
    WOKR_MODE_MANUAL = 0, // 手动模式
    WOKR_MODE_AUTO,       // 自动模式
    WOKR_MODE_ORG,        // 原点复归
    WORK_MODE_NUM,
};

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
    UI_TEXT_BROWSER,
};

struct RegData
{
    double axisPos[AXIS_NUM] = {0};
    double axisRpm[AXIS_NUM] = {0};
    double axisAcc[AXIS_NUM] = {0};
    double axisLoad[AXIS_NUM] = {0};
    uint32_t axisErr[AXIS_NUM] = {0};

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
    void updateAppSta(bool isUpdate = true);
    void updateTcpSta();
    void updateDISta();
    void updateDOSta();
    void updateInputReg();
    void updateReg();

    
    void appendServoErrMsg(const int errCode, QString &msg);
    void dealRegCache2UI(uint16_t addr, MB_DATA_TYPE dataType, void* data, UI_TYPE uiType, void *uiPtr);
    void dealInputRegCache2UI(uint16_t addr, MB_DATA_TYPE dataType, void* data, UI_TYPE uiType, void *uiPtr);
};
#endif // MODBUS_POLL_H
