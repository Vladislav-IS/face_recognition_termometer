#include "authorization.h"
#include "serverconnector.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    ServerConnector::getInstance();

    Authorization w;
    w.show();

    return a.exec();
}
