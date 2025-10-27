#include "modbus_poll.h"
#include "ui_modbus_poll.h"


#define UI_BACKGROUND_YELLOW ("background:yellow;")
#define UI_BACKGROUND_NONE   ("")


modbusPoll::modbusPoll(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::modbusPoll)
{
    ui->setupUi(this);

    modbusPollProcess = new std::thread(modbusProcess);
    modbusPollProcess->detach();

    init();
}

modbusPoll::~modbusPoll()
{
    delete ui;
}

int modbusPoll::init()
{   
    // 初始化UI
    showDefaultUi();
    // 信号连接
    connectInit();
    // 获取控件
    initUICache();

    // 初始化modbus地址
    while (mbPtr == nullptr) { getModbusMapPtr(mbPtr); }
    labAppSta->setText("缓存初始化完成");

    // 创建周期函数
    QTimer *timer1 = new QTimer(this);
    connect(timer1, &QTimer::timeout, [&]() { update(); });
    timer1->start(500);

    return 0;
}

int modbusPoll::initUICache()
{
    // label_DI_0 label_DI_1 ...
    const QString lb_MatchName = "label_DI_";
    for (int i = 0; i <= DI_NUM; i++) {
        QString lb_fullName = lb_MatchName + QString::number(i);
        QLabel *lb = ui->tw_DI->findChild<QLabel *>(lb_fullName);
        lb_DIVec.push_back(lb);
    }

    //  pb_DO_0 pb_DO_1 ...
    const QString pb_MatchName = "pb_DO_";
    for (int i = 0; i <= DO_NUM; i++) {
        QString pb_fullName = pb_MatchName + QString::number(i);
        QPushButton *pb = ui->tw_DO->findChild<QPushButton *>(pb_fullName);
        pb_DOVec.push_back(pb);
    }

    
    // 输入寄存器地址映射类型
    inputRegMap = {
        {0x0000, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisPos[AXIS_Y], UI_LCD_NUM, ui->lcdNum_pos_1)},
        {0x0004, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisPos[AXIS_MX], UI_LCD_NUM, ui->lcdNum_pos_2)},
        {0x0008, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisPos[AXIS_MZ], UI_LCD_NUM, ui->lcdNum_pos_3)},
        {0x000C, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisPos[AXIS_SX], UI_LCD_NUM, ui->lcdNum_pos_4)},
        {0x0010, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisPos[AXIS_SZ], UI_LCD_NUM, ui->lcdNum_pos_5)},
        // 运行状态码
        {0x0014, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.ctrlSta, UI_LABEL, ui->label_ctrlSta)},
        // 转速 rpm
        {0x0016, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.axisRpm[AXIS_Y], UI_LCD_NUM, ui->lcdNum_rpm_1)},
        {0x001A, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.axisRpm[AXIS_MX], UI_LCD_NUM, ui->lcdNum_rpm_2)},
        {0x001E, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.axisRpm[AXIS_MZ], UI_LCD_NUM, ui->lcdNum_rpm_3)},
        {0x0022, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.axisRpm[AXIS_SX], UI_LCD_NUM, ui->lcdNum_rpm_4)},
        {0x0026, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.axisRpm[AXIS_SZ], UI_LCD_NUM, ui->lcdNum_rpm_5)},
        // 加速度 m/(s^2)
        {0x002A, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisAcc[AXIS_Y], UI_LCD_NUM, ui->lcdNum_acc_1)},
        {0x002E, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisAcc[AXIS_MX], UI_LCD_NUM, ui->lcdNum_acc_2)},
        {0x0032, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisAcc[AXIS_MZ], UI_LCD_NUM, ui->lcdNum_acc_3)},
        {0x0036, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisAcc[AXIS_SX], UI_LCD_NUM, ui->lcdNum_acc_4)},
        {0x003A, MbAdsInfo(MB_DATA_TYPE::DOUBLE64, &regData.axisAcc[AXIS_SZ], UI_LCD_NUM, ui->lcdNum_acc_5)},
        // 轴错误码（轴警报码）
        {0x003E, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_Y], UI_LABEL, ui->label_alarm)},
        {0x0040, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_MX], UI_LABEL, ui->label_alarm)},
        {0x0042, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_MZ], UI_LABEL, ui->label_alarm)},
        {0x0044, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_SX], UI_LABEL, ui->label_alarm)},
        {0x0046, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_SZ], UI_LABEL, ui->label_alarm)},
        // 生产管理
        {0x0048, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.takeOutTime, UI_LABEL, ui->label_takeOutTime)},
        {0x004A, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.moldingTime, UI_LABEL, ui->label_moldingTime)},
        {0x004C, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.timePeriod, UI_LABEL, ui->label_timePeriod)},
        {0x004E, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.predProdNum, UI_LABEL, ui->label_predProgNum)},
        {0x0050, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.rejectNum, UI_LABEL, ui->label_rejectNum)},
        {0x0052, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.takeOutTimes, UI_LABEL, ui->label_takeOutTimes)},
        // 挡位模式
        {0x0054, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.workMode, UI_LABEL, ui->label_mode)},
        // 负载率
        {0x0056, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.axisLoad[AXIS_Y], UI_LCD_NUM, ui->lcdNum_load_1)},
        {0x0058, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.axisLoad[AXIS_MX], UI_LCD_NUM, ui->lcdNum_load_2)},
        {0x005A, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.axisLoad[AXIS_MZ], UI_LCD_NUM, ui->lcdNum_load_3)},
        {0x005C, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.axisLoad[AXIS_SX], UI_LCD_NUM, ui->lcdNum_load_4)},
        {0x005E, MbAdsInfo(MB_DATA_TYPE::FLOAT32, &regData.axisLoad[AXIS_SZ], UI_LCD_NUM, ui->lcdNum_load_5)},
    };

    regMap = {
        {0x0000, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.orgModeSpd, UI_LCD_NUM, ui->lcdNum_orgSpdPec)},
        {0x0002, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.manualModeSpd, UI_LCD_NUM, ui->lcdNum_ManuSpdPec)},
        {0x0004, MbAdsInfo(MB_DATA_TYPE::INT32, &regData.autoModeSpd, UI_LCD_NUM, ui->lcdNum_AutoSpdPec)},
    };

    return 0;
}

int modbusPoll::showDefaultUi()
{
    ui->stackedWidget->setCurrentIndex(0);
    ui->tw_DI->setCurrentIndex(0);
    ui->tw_DO->setCurrentIndex(0);

    const QString styleSheetView = "background: #cdcdcd; border: 0px solid #e6e6e6;border-radius: 6px;";
    const QString styleSheetText = "background: #e6e6e6; border: 0px solid #e6e6e6;border-radius: 0px;";

    // 初始化状态栏
    QLabel *labCell1 = new QLabel("软件状态:", this);
    labCell1->setStyleSheet(styleSheetView);
    labAppSta = new QLabel("正在初始化UI...", this);
    labAppSta->setStyleSheet(styleSheetText);
    QLabel *labCell3 = new QLabel("Modbus通信状态:", this);
    labCell3->setStyleSheet(styleSheetView);
    labTcpSta = new QLabel("正在建立Modbus通信...", this);
    labTcpSta->setStyleSheet(styleSheetText);
    labTcpSta->setMinimumWidth(300);

    // 将初始化的标签添加到底部状态栏上
    ui->statusbar->addWidget(labCell1);
    ui->statusbar->addWidget(labAppSta);
    ui->statusbar->addWidget(labCell3);
    ui->statusbar->addWidget(labTcpSta);

    return 0;
}

int modbusPoll::connectInit()
{
    connect(ui->pushButton_1, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(0); /* mbPtr->tab_input_bits[0] = !mbPtr->tab_input_bits[0]; */});
    connect(ui->pushButton_2, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(1); });
    connect(ui->pushButton_3, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(2); });
    connect(ui->pushButton_4, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(3); });
    connect(ui->pushButton_5, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(4); });

    return 0;
}





void modbusPoll::update()
{
    updateTcpSta();
    updateDISta();
    updateDOSta();
    updateInputReg();
    updateReg();
}


void modbusPoll::updateTcpSta()
{
    int tcpSta = getModbusTcpSta();
    if (tcpSta == prevTcpSta) { return; }
    prevTcpSta = tcpSta;

    if (tcpSta == MODBUS_TCP_STA_UNKNOW) {
        labAppSta->setText("未知");
    } else if (tcpSta == MODBUS_TCP_STA_SUCCESS) {
        labAppSta->setText("已连接");
    } else if (tcpSta == MODBUS_TCP_STA_FAILE) {
        labAppSta->setText("断开");
    }
}



void modbusPoll::updateDISta()
{
    static int prevSta[MODBUS_INPUT_BITS_NB];

    for (int i = 0; i < (int)lb_DIVec.size(); i++) {
        QLabel *label = lb_DIVec[i];
        int sta = mbPtr->tab_input_bits[i];
        if (label == nullptr) { continue; }
        if (prevSta[i] == sta) { continue; }
        prevSta[i] = sta;

        if (sta) {
            label->setStyleSheet(UI_BACKGROUND_YELLOW);
        } else {
            label->setStyleSheet(UI_BACKGROUND_NONE);
        }
    }
}



void modbusPoll::updateDOSta()
{
    static int prevSta[MODBUS_BITS_NB];

    for (int i = 0; i < (int)pb_DOVec.size(); i++) {
        QPushButton *pb = pb_DOVec[i];
        int sta = mbPtr->tab_bits[i];
        if (pb == nullptr) { continue; }
        if (prevSta[i] == sta) { continue; }
        prevSta[i] = sta;

        if (sta) {
            pb->setStyleSheet(UI_BACKGROUND_YELLOW);
        } else {
            pb->setStyleSheet(UI_BACKGROUND_NONE);
        }
    }
}



void modbusPoll::updateInputReg()
{

}



void modbusPoll::updateReg()
{

}
