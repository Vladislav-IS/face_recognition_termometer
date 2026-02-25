#ifndef APPTCPSERVER_H
#define APPTCPSERVER_H

#include <QObject>
#include <QTcpSocket>
#include <QAbstractSocket>
#include <QNetworkInterface>
#include <QTcpServer>
#include <QList>
#include <QSslSocket>
#include <QSslCertificate>
#include <QSslKey>
#include "apptcpclient.h"
#include "dbconnector.h"

class AppTcpServer : public QTcpServer
{
    Q_OBJECT

    QList<QSslSocket*> sockets;
    QList<bool> PCClients;

public:
    explicit AppTcpServer(QObject *parent = nullptr);
    void startServer();

protected:
    void incomingConnection(qintptr handle) override;

public slots:
    void writeToAllSockets(QJsonDocument);
    void deleteSocket(QSslSocket*);
    void markClient(QSslSocket*);
};


#endif // APPTCPSERVER_H
