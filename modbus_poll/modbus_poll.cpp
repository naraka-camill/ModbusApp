#include "modbus_poll.h"
#include "ui_modbus_poll.h"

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
    timer1->start(200);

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


    return 0;
}

int modbusPoll::showDefaultUi()
{
    ui->stackedWidget->setCurrentIndex(0);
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
    static QString qssYellow = "background:yellow;";
    static QString qssNone = "";

    static int prevSta[MODBUS_INPUT_BITS_NB];

    for (int i = 0; i < (int)lb_DIVec.size(); i++) {
        QLabel *label = lb_DIVec[i];
        int sta = mbPtr->tab_input_bits[i];
        if (label == nullptr) { continue; }
        if (prevSta[i] == sta) { continue; }
        prevSta[i] = sta;

        if (sta) {
            label->setStyleSheet(qssYellow);
        } else {
            label->setStyleSheet(qssNone);
        }
    }

}



void modbusPoll::updateDOSta()
{

}



void modbusPoll::updateInputReg()
{

}



void modbusPoll::updateReg()
{

}
