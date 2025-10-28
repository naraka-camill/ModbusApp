#include "modbus_poll.h"
#include "ui_modbus_poll.h"


#define UI_BACKGROUND_YELLOW ("background:yellow;")
#define UI_BACKGROUND_NONE   ("")

#define APP_READY_STA        ("待机")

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
    // 获取控件
    initUICache();
    // 信号连接
    connectInit();

    // 初始化modbus地址
    while (mbPtr == nullptr) { getModbusMapPtr(mbPtr); }
    labAppSta->setText(APP_READY_STA);

    // 创建周期函数
    QTimer *timer1 = new QTimer(this);
    connect(timer1, &QTimer::timeout, [&]() { update(); });
    timer1->start(UI_RATE_MS);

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
        {0x003E, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_Y], UI_TEXT_BROWSER, ui->textBrow_alarm)},
        {0x0040, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_MX], UI_TEXT_BROWSER, ui->textBrow_alarm)},
        {0x0042, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_MZ], UI_TEXT_BROWSER, ui->textBrow_alarm)},
        {0x0044, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_SX], UI_TEXT_BROWSER, ui->textBrow_alarm)},
        {0x0046, MbAdsInfo(MB_DATA_TYPE::UINT32, &regData.axisErr[AXIS_SZ], UI_TEXT_BROWSER, ui->textBrow_alarm)},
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

    const QString styleSheetView = "background: #71b468; border: 0px solid #e6e6e6;border-radius: 3px;";
    const QString styleSheetText = "background: #e6e6e6; border: 0px solid #e6e6e6;border-radius: 0px;";

    // 初始化状态栏
    QLabel *labCell1 = new QLabel("软件状态v1.0.1:", this);
    labCell1->setStyleSheet(styleSheetView);
    labAppSta = new QLabel("正在初始化UI...", this);
    labAppSta->setStyleSheet(styleSheetText);
    QLabel *labCell3 = new QLabel("Modbus通信状态:", this);
    labCell3->setStyleSheet(styleSheetView);
    labTcpSta = new QLabel("正在建立Modbus通信...", this);
    labTcpSta->setStyleSheet(styleSheetText);
    // labTcpSta->setMinimumWidth(300);

    // 将初始化的标签添加到底部状态栏上
    ui->statusbar->addWidget(labCell1);
    ui->statusbar->addWidget(labAppSta);
    ui->statusbar->addPermanentWidget(labCell3);
    ui->statusbar->addPermanentWidget(labTcpSta);

    return 0;
}


#define ADDR_ORG_SPD   (0x0000)
#define ADDR_MANU_SPD  (0x0002)
#define ADDR_AUTO_SPD  (0x0004)
int modbusPoll::connectInit()
{
    connect(ui->pushButton_1, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(0); /* mbPtr->tab_input_bits[0] = !mbPtr->tab_input_bits[0]; */});
    connect(ui->pushButton_2, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(1); });
    connect(ui->pushButton_3, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(2); });
    connect(ui->pushButton_4, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(3); });
    connect(ui->pushButton_5, &QPushButton::clicked, [&](){ ui->stackedWidget->setCurrentIndex(4); });
    
    connect(ui->pb_setOrgSpd, &QPushButton::clicked, [&](){
        const int nb = 2;
        int val = ui->spinBox_orgSpdPec->value();
        val = val * 100;
        uint16_t data[nb];
        MODBUS_SET_INT32_TO_INT16(data, 0, val);
        writeModbusRegNonBlock(ADDR_ORG_SPD, nb, data);
        char text[100];
        sprintf(text, "写入寄存器[0x%04X~0x%04X]=%d", ADDR_ORG_SPD, ADDR_ORG_SPD + nb, val);
        labAppSta->setText(text);
        updateAppSta(false);
    });
    connect(ui->pb_setManuSpd, &QPushButton::clicked, [&](){
        const int nb = 2;
        int val = ui->spinBox_ManuSpdPec->value();
        val = val * 100;
        uint16_t data[nb];
        MODBUS_SET_INT32_TO_INT16(data, 0, val);
        writeModbusRegNonBlock(ADDR_MANU_SPD, nb, data);
        char text[100];
        sprintf(text, "写入寄存器[0x%04X~0x%04X]=%d", ADDR_MANU_SPD, ADDR_MANU_SPD + nb, val);
        labAppSta->setText(text);
        updateAppSta(false);
    });
    connect(ui->pb_setAutoSpd, &QPushButton::clicked, [&](){
        const int nb = 2;
        int val = ui->spinBox_AutoSpdPec->value();
        val = val * 100;
        uint16_t data[nb];
        MODBUS_SET_INT32_TO_INT16(data, 0, val);
        writeModbusRegNonBlock(ADDR_AUTO_SPD, nb, data);
        char text[100];
        sprintf(text, "写入寄存器[0x%04X~0x%04X]=%d", ADDR_AUTO_SPD, ADDR_AUTO_SPD + nb, val);
        labAppSta->setText(text);
        updateAppSta(false);
    });

    // DO
    for (int i = 0; i < DO_NUM; i++) {
        QPushButton *pb = pb_DOVec[i];
        if (pb == nullptr) { continue; }

        connect(pb, &QPushButton::clicked, [=](){
            int sta = mbPtr->tab_bits[i];
            writeModbusBitNonBlock(i, !sta);
            char text[100];
            sprintf(text, "写入线圈[0x%04X]=%d", i, !sta);
            labAppSta->setText(text);
            updateAppSta(false);
        });
    }


    return 0;
}





void modbusPoll::update()
{
    updateAppSta();
    updateTcpSta();
    updateDISta();
    updateDOSta();
    updateInputReg();
    updateReg();
}

void modbusPoll::updateAppSta(bool isUpdate)
{
    static int cnt = 0;

    if (!isUpdate) {
        cnt = 0;
        return;
    }

    while (cnt++ < 10) { return; }
    cnt = 0;

    if (labAppSta->text() != APP_READY_STA) {
        labAppSta->setText(APP_READY_STA);
    }
}

void modbusPoll::updateTcpSta()
{
    int tcpSta = getModbusTcpSta();
    if (tcpSta == prevTcpSta) { return; }
    prevTcpSta = tcpSta;

    if (tcpSta == MODBUS_TCP_STA_UNKNOW) {
        labTcpSta->setText("未知");
    } else if (tcpSta == MODBUS_TCP_STA_SUCCESS) {
        labTcpSta->setText("已连接");
    } else if (tcpSta == MODBUS_TCP_STA_FAILE) {
        labTcpSta->setText("断开");
    } else if (tcpSta == MODBUS_TCP_STA_NO_CONNECT) {
        labTcpSta->setText("未连接");
    }
}



void modbusPoll::updateDISta()
{
    static uint8_t prevSta[MODBUS_INPUT_BITS_NB];

    for (int i = 0; i < (int)lb_DIVec.size(); i++) {
        QLabel *label = lb_DIVec[i];
        uint8_t sta = mbPtr->tab_input_bits[i];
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
    static uint8_t prevSta[MODBUS_BITS_NB];

    for (int i = 0; i < (int)pb_DOVec.size(); i++) {
        QPushButton *pb = pb_DOVec[i];
        uint8_t sta = mbPtr->tab_bits[i];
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
    static uint16_t prevReg[MODBUS_INPUT_REGISTERS_NB];

    for (auto &pair : inputRegMap) {
        uint16_t addr = pair.first;
        MbAdsInfo mbAdsInfo = pair.second;
        MB_DATA_TYPE dataType = mbAdsInfo.dataType;
        void *dataPtr = mbAdsInfo.dataPtr;
        UI_TYPE uiType = mbAdsInfo.uiType;
        void *uiPtr = mbAdsInfo.uiPtr;

        int offsetAddr;
        uint16_t *mbData = &(mbPtr->tab_input_registers[addr]);
        uint16_t *prevMbData = &(prevReg[addr]);

        switch (dataType) {
            case MB_DATA_TYPE::INT16: 
            case MB_DATA_TYPE::UINT16: offsetAddr = 0; break;
            case MB_DATA_TYPE::INT32: 
            case MB_DATA_TYPE::UINT32: 
            case MB_DATA_TYPE::FLOAT32:  offsetAddr = 2; break;
            case MB_DATA_TYPE::INT64:
            case MB_DATA_TYPE::UINT64:
            case MB_DATA_TYPE::DOUBLE64: offsetAddr = 4; break;
            case MB_DATA_TYPE::STRING: offsetAddr = 4; break;
            default: offsetAddr = 0; break;
        }

        // 检查值是否变化
        bool isChange = false;
        for (int i = 0; i < offsetAddr; i++) {
            if (prevMbData[i] != mbData[i]) {
                prevMbData[i] = mbData[i];
                isChange = true;
            }
        }

        if (!isChange) { continue; }

        // 值变化后，更新结构MbAdsInfo数据缓存
        if (dataType == MB_DATA_TYPE::UINT16) {
            int16_t val = mbData[0];
            *((uint16_t *)dataPtr) = *((uint16_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::INT16) {
            int16_t val = mbData[0];
            *((int16_t *)dataPtr) = *((int16_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::UINT32) {
            int32_t val = MODBUS_GET_INT32_FROM_INT16(mbData, 0);
            *((uint32_t *)dataPtr) = *((uint32_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::INT32) {
            int32_t val = MODBUS_GET_INT32_FROM_INT16(mbData, 0);
            *((int32_t *)dataPtr) = *((int32_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::FLOAT32) {
            int32_t val = MODBUS_GET_INT32_FROM_INT16(mbData, 0);
            *((float *)dataPtr) = *((float *)&(val));
        } else if (dataType == MB_DATA_TYPE::UINT64) {
            int64_t val = MODBUS_GET_INT64_FROM_INT16(mbData, 0);
            *((uint64_t *)dataPtr) = *((uint64_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::INT64) {
            int64_t val = MODBUS_GET_INT64_FROM_INT16(mbData, 0);
            *((int64_t *)dataPtr) = *((int64_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::DOUBLE64) {
            int64_t val = MODBUS_GET_INT64_FROM_INT16(mbData, 0);
            *((double *)dataPtr) = *((double *)&(val));
        }
        
        // 更新对应UI
        dealInputRegCache2UI(addr, dataType, dataPtr, uiType, uiPtr);
    }
}

/**
    addr: 根据modbus地址对某些（大部分情况下为label）ui控件的显示进行特殊处理
 */
#define ADDR_CTRL_STA             (0x0014)
#define ADDR_WORK_MODE            (0x0054)
#define ADDR_ALARM_BEGIN          (0x003E)
#define ADDR_ALARM_END            (0x0046)
#define ADDR_PRODUCT_MANAGE_BEGIN (0x0048)
#define ADDR_PRODUCT_MANAGE_END   (0x0052)

#define ADDR_AXIS_POS_BEGIN (0x0000)
#define ADDR_AXIS_POS_END   (0x0010)


void modbusPoll::dealInputRegCache2UI(uint16_t addr, MB_DATA_TYPE dataType, void* data, UI_TYPE uiType, void *uiPtr)
{
    if (uiType == UI_LCD_NUM) {
        QLCDNumber *lcdNum = (QLCDNumber *)uiPtr;
        if (dataType == MB_DATA_TYPE::DOUBLE64) {
            double val = *((double *)data);
            if (ADDR_AXIS_POS_BEGIN <= addr && addr <=ADDR_AXIS_POS_END) {
                val = val * 1000.0;
            }
            if (abs(val) < 0.01)
                val = 0.0;
            lcdNum->display(val);
        }
        else if (dataType == MB_DATA_TYPE::INT32) {
            lcdNum->display(*(int32_t *)data);
        }
        else if (dataType == MB_DATA_TYPE::FLOAT32) {
            float val = *(float *)data;
            if (abs(val) < 0.01)
                val = 0.0;
            lcdNum->display(*(float *)data);
        }
    } else if (uiType == UI_LABEL) {
        QLabel *label = (QLabel *)uiPtr;
        QString text;
        if (addr == ADDR_CTRL_STA) {
            int ctrlSta = regData.ctrlSta;
            switch (ctrlSta) {
                case POWER_AGAIN:     text = "需断电并【等待30秒】再上电"; break;
                case NOT_CONN:        text = "未连接控制器"; break;
                case INIT_FAIL:       text = "初始化失败"; break;
                case MUST_REBOOT:     text = "须重启"; break;
                case SERVO_ERR:       text = "伺服错误"; break;
                case EMERG_STOP:      text = "急停"; break;
                case NOT_INIT:        text = "未初始化"; break;
                case READY:           text = "待机"; break;
                case AUTO_ZC_RUN:     text = "自动原点复归运行中"; break;
                case MPG_CTRL_RUN:    text = "手轮控制运行中"; break;
                case MANUAL_CTRL_RUN: text = "手动控制运行中"; break;
                case AUTO_CTRL_RUN:   text = "自动运转运行中"; break;
                default:              text = "无状态"; break;
            }
        } else if (addr == ADDR_WORK_MODE) {
            int mode = regData.workMode;
            switch (mode) {
                case WOKR_MODE_MANUAL: text = "手动模式"; break;
                case WOKR_MODE_AUTO:   text = "自动模式"; break;
                case WOKR_MODE_ORG:    text = "原点复归"; break;
                default:               text = "无状态"; break;
            }

        } else if (ADDR_PRODUCT_MANAGE_BEGIN <= addr && addr <= ADDR_PRODUCT_MANAGE_END) {
            if (dataType == MB_DATA_TYPE::INT32) {
                text = QString::number(*((int32_t *)data));
            } else if (dataType == MB_DATA_TYPE::FLOAT32) {
                text = QString::number(*((float *)data));
            }
        } else {
            QString text = QString::number(*((int32_t *)data));
        }
        label->setText(text);
    } else if (uiType == UI_TEXT_BROWSER) {
        QTextBrowser *textBrow = (QTextBrowser *)uiPtr;
        QString text;
        textBrow->setText(" ");
        if (ADDR_ALARM_BEGIN <= addr && addr <= ADDR_ALARM_END) {
            bool isErr = false;
            for (int i = AXIS_Y; i < AXIS_NUM; i++) {
                if (regData.axisErr[i] != 0) {
                    isErr = true;
                    QString textColor = QString("<font color=\"#822db8\">%1</font>");
                    // QString textColor = QString("%1");
                    textColor = textColor.arg("轴" + QString::number(i + 1) + "伺服报错(错误码:0x" +QString::number(regData.axisErr[i], 16) + ")");
                    textBrow->append(textColor);
                    QString text;
                    appendServoErrMsg(regData.axisErr[i], text);
                    textBrow->append(text);
                }
            }
            if (!isErr) {
                textBrow->append("无警报");
            }
        }
    }
}



void modbusPoll::updateReg()
{
    static uint16_t prevReg[MODBUS_REGISTERS_NB];
    
    for (auto &pair : regMap) {
        uint16_t addr = pair.first;
        MbAdsInfo mbAdsInfo = pair.second;
        MB_DATA_TYPE dataType = mbAdsInfo.dataType;
        void *dataPtr = mbAdsInfo.dataPtr;
        UI_TYPE uiType = mbAdsInfo.uiType;
        void *uiPtr = mbAdsInfo.uiPtr;

        int offsetAddr;
        uint16_t *mbData = &(mbPtr->tab_registers[addr]);
        uint16_t *prevMbData = &(prevReg[addr]);

        switch (dataType) {
            case MB_DATA_TYPE::INT16: 
            case MB_DATA_TYPE::UINT16: 
            case MB_DATA_TYPE::INT32: 
            case MB_DATA_TYPE::UINT32: 
            case MB_DATA_TYPE::FLOAT32:  offsetAddr = 2; break;
            case MB_DATA_TYPE::INT64:
            case MB_DATA_TYPE::UINT64:
            case MB_DATA_TYPE::DOUBLE64: offsetAddr = 4; break;
            case MB_DATA_TYPE::STRING: offsetAddr = 4; break;
            default: offsetAddr = 0; break;
        }

        // 检查值是否变化
        bool isChange = false;
        for (int i = 0; i < offsetAddr; i++) {
            if (prevMbData[i] != mbData[i]) {
                prevMbData[i] = mbData[i];
                isChange = true;
            }
        }

        if (!isChange) { continue; }

        // 值变化后，更新结构MbAdsInfo数据缓存
        if (dataType == MB_DATA_TYPE::UINT16) {
            int16_t val = mbData[0];
            *((uint16_t *)dataPtr) = *((uint16_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::INT16) {
            int16_t val = mbData[0];
            *((int16_t *)dataPtr) = *((int16_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::UINT32) {
            int32_t val = MODBUS_GET_INT32_FROM_INT16(mbData, 0);
            *((uint32_t *)dataPtr) = *((uint32_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::INT32) {
            int32_t val = MODBUS_GET_INT32_FROM_INT16(mbData, 0);
            *((int32_t *)dataPtr) = *((int32_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::FLOAT32) {
            int32_t val = MODBUS_GET_INT32_FROM_INT16(mbData, 0);
            *((float *)dataPtr) = *((float *)&(val));
        } else if (dataType == MB_DATA_TYPE::UINT64) {
            int64_t val = MODBUS_GET_INT64_FROM_INT16(mbData, 0);
            *((uint64_t *)dataPtr) = *((uint64_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::INT64) {
            int64_t val = MODBUS_GET_INT64_FROM_INT16(mbData, 0);
            *((int64_t *)dataPtr) = *((int64_t *)&(val));
        } else if (dataType == MB_DATA_TYPE::DOUBLE64) {
            int64_t val = MODBUS_GET_INT64_FROM_INT16(mbData, 0);
            *((double *)dataPtr) = *((double *)&(val));
        }

        // 更新对应UI
        dealRegCache2UI(addr, dataType, dataPtr, uiType, uiPtr);
    }
}

#define ADDR_MODE_SPD_BEGIN   (0x0000)
#define ADDR_MODE_SPD_END     (0x0004)
void modbusPoll::dealRegCache2UI(uint16_t addr, MB_DATA_TYPE dataType, void* data, UI_TYPE uiType, void *uiPtr)
{
    if (uiType == UI_LCD_NUM) {
        QLCDNumber *lcdNum = (QLCDNumber *)uiPtr;
        if (dataType == MB_DATA_TYPE::DOUBLE64) {
            lcdNum->display(*((double *)data));
        }
        else if (dataType == MB_DATA_TYPE::INT32) {
            int val = *((int32_t *)data);
            if (ADDR_MODE_SPD_BEGIN <= addr && addr <= ADDR_MODE_SPD_END) {
                val = val / 100;
            }
            lcdNum->display(val);
        }
        else if (dataType == MB_DATA_TYPE::FLOAT32) {
            lcdNum->display(*(float *)data);
        }
    } else if (uiType == UI_LABEL) {
        QLabel *label = (QLabel *)uiPtr;
        QString text;
        label->setText(text);
    }
}


void modbusPoll::appendServoErrMsg(const int errCode, QString &msg)
{
    std::vector<QString> errMsgVec = {
        QObject::tr("i2t过载保护"),
        QObject::tr("过流保护"),
        QObject::tr("超速飞车"),
        QObject::tr("过载保护"),
        QObject::tr("增量式编码器初始化失败"),
        QObject::tr("母线过压"),
        QObject::tr("母线欠压"),
        QObject::tr("堵转保护"),
        // "电流传感器零漂故障", 改成下行
        QObject::tr("请松开急停, 断电等待20s, 再上电"),
        QObject::tr("a相零漂初始化失败"),
        QObject::tr("b相零漂初始化失败"),
        QObject::tr("IPM故障"),
        QObject::tr("编码器故障"),
        QObject::tr("编码器过热, 电机过热"),
        QObject::tr("多摩川通讯CRC故障"),
        QObject::tr("编码器IP通讯超时"),
        QObject::tr("软件内部参数错误"),
        QObject::tr("位置超差"),
        QObject::tr("Linux心跳包故障"),
    };

    std::vector<QString> adviceMsgVec = {
QObject::tr("表示检测到过载情况，过载可能导致设备过热或损坏。\
1.检查负载是否过大。\
2.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("表示驱动器电流超过了设定值，可能是电气故障或机械问题引起的。\
1.检查负载是否过大。\
2.检查电源是否稳定，电压异常可能导致电流波动。\
3.检查线缆是否出现老化、短路或断路情况。\
4.检查【机械参数-加速度上限、最小加速时间】设置是否合理。\
5.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("表示马达的实际速度超出了伺服驱动器设定的安全速度范围。\
1.检查马达编码器是否损坏。\
2.检查【机械参数-马达最大转速、加速度上限、最小加速时间】设置是否合理。\
3.检查【驱动器参数-位置比例增益】设置是否合理。\
4.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("表示驱动器负载电流超过额定容量，可能是由负载过大、机械阻力过大或电气故障引起的。\
1.检查负载是否过大。\
2.检查【机械参数-加速度上限、最小加速时间】设置是否合理。\
3.检查抱闸是否正常打开。\
4.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("1.检查马达编码器是否损坏。\
2.检查马达线缆是否出现老化、短路或断路情况。"),

QObject::tr("表示直流母线电压超出设定范围。\
1.检查电源电压是否过高，或不稳定。\
2.检查是否连接制动电阻，或制动电阻已损坏。\
3.检查【机械参数-加速度上限、最小加速时间】设置是否合理。"),

QObject::tr("表示直流母线电压低于设定范围。\
1.检查电源电压是否过低，或不稳定。\
2.检查是否未连接制动电阻，或制动电阻已损坏。"),

QObject::tr("表示马达无法正常转动，通常由于机械问题卡住引起的。\
1.检查负载是否过大。\
2.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("表示电流传感器检测信号存在偏移，导致无法准确检测电流实际值。\
1.检查外部是否存在严重的EMI电磁干扰。\
2.检查线缆是否出现老化、短路或断路情况。"),

QObject::tr("表示电流传感器检测信号存在偏移，导致无法准确检测电流实际值。\
1.检查外部是否存在严重的EMI电磁干扰。\
2.检查线缆是否出现老化、短路或断路情况。"),

QObject::tr("表示电流传感器检测信号存在偏移，导致无法准确检测电流实际值。\
1.检查外部是否存在严重的EMI电磁干扰。\
2.检查线缆是否出现老化、短路或断路情况。"),

QObject::tr("表示检测到IPM出现故障。\
1.检查驱控一体电源是否过压。\
2.检查驱控一体、马达是否过热。\
3.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("表示检测到编码器出现故障。\
1.检查马达编码器是否损坏。\
2.检查线缆是否出现老化、短路或断路情况。\
3.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("表示检测到马达及编码器过热。\
1.检查负载是否过大。\
2.检查环境温度是否过高。\
3.尝试点击画面右下角【清除错误】按钮，使用手动操作低速运转马达，观察是否存在卡滞、堵转现象。"),

QObject::tr("表示检测到编码器通讯故障。\
1.检查马达编码器是否损坏。\
2.检查线缆是否出现老化、短路或断路情况。\
3.检查外部是否存在严重的EMI电磁干扰。"),

QObject::tr("表示检测到编码器IP通讯超时。\
1.检查马达编码器是否损坏。\
2.检查线缆是否出现老化、短路或断路情况。\
3.检查外部是否存在严重的EMI电磁干扰。"),

QObject::tr("表示检测到软件参数错误。"),

QObject::tr("表示马达位置偏差超出了设定范围。可能是由于机械问题、驱动器参数设置不当引起的。\
1.检查负载是否过大。\
2.检查抱闸是否正常打开。\
3.检查动力线(U,V,W)。\
4.检查【机械参数-加速度上限、最小加速时间】设置是否合理。\
5.检查【驱动器参数-位置比例增益、速度比例增益、位置超差范围】设置是否合理。"),

QObject::tr("表示检测到软件心跳包错误。"),
    };

    for (unsigned int i = 0; i < errMsgVec.size(); i++) {
        if (Util_isBitSet(errCode, i)) {
            // msg += ("\n- " + errMsgVec[i]);
            // msg += ("\n- " + errMsgVec[i] + "\n" + adviceMsgVec[i] + "\n");
            msg.append("\n- " + errMsgVec[i]);
            msg.append("\n- " + adviceMsgVec[i] + "\n");
        }
    }
}
