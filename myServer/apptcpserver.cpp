#include "apptcpserver.h"

AppTcpServer::AppTcpServer(QObject *parent) : QTcpServer(parent)
{
    QString address;
        QList<QHostAddress> addressesList = QNetworkInterface::allAddresses();
        for (int i = 0; i < addressesList.size(); ++i) {
            if (addressesList.at(i) != QHostAddress::LocalHost &&
                addressesList.at(i).toIPv4Address()) {
                address = addressesList.at(i).toString();
                break;
            }
        }
        if (address.isEmpty())
            address = QHostAddress(QHostAddress::LocalHost).toString();
    qDebug()<<address;

    connect(DBConnector::getInstance(),&DBConnector::dataForAll,this,&AppTcpServer::writeToAllSockets);
}

void AppTcpServer::startServer()
{
    if (listen(QHostAddress::Any,2323))
    {
        qDebug() << "Started";
    }
    else
    {
        qDebug() << "Didn't start";
    }
}

void AppTcpServer::incomingConnection(qintptr handle)
{
    AppTcpClient* appClient = new AppTcpClient(this);
    appClient->setSocket(handle);
    sockets << appClient->getSocket();
    connect(appClient,&AppTcpClient::socketToDelete, this, &AppTcpServer::deleteSocket);
    connect(appClient,&AppTcpClient::thisIsClient, this, &AppTcpServer::markClient);
    PCClients << false;
}

void AppTcpServer::writeToAllSockets(QJsonDocument doc)
{
    for (int i=0; i<sockets.length();i++)
    {
        if (PCClients[i]==true)
            sockets[i]->write(doc.toJson());
    }
    qDebug()<<"Sent "<<doc;
}

void AppTcpServer::deleteSocket(QSslSocket* sock)
{
    int ind = sockets.indexOf(sock);
    sockets.removeAt(ind);
    PCClients.removeAt(ind);
}

void AppTcpServer::markClient(QSslSocket *sock)
{
    PCClients[sockets.indexOf(sock)] = true;
    qDebug()<<PCClients;
}
