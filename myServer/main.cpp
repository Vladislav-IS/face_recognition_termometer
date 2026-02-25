#include "dbconnector.h"
#include "apptcpserver.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    DBConnector::dbHost="localhost";
    DBConnector::dbName="Rabota";
    DBConnector::dbUser = "postgres";
    DBConnector::dbPass = "1234";
    DBConnector::getInstance();

    AppTcpServer appTcpServer;
    appTcpServer.startServer();

    return a.exec();
}
