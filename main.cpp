#include "modbus_poll/modbus_poll.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    QApplication a(argc, argv);
    modbusPoll w;
    w.show();
    return a.exec();
}
