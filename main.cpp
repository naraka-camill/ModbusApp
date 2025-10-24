#include "modbus_poll/modbus_poll.h"
#include <QFontDatabase>
#include <QApplication>

int main(int argc, char *argv[])
{
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    // 启用高 DPI 缩放
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication a(argc, argv);
    modbusPoll w;
    w.show();
    return a.exec();
}
