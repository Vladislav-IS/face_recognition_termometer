#ifndef APPTCPCLIENT_H
#define APPTCPCLIENT_H

#include <QObject>
#include <QObject>
#include <QTcpSocket>
#include <QSslSocket>
#include <QSslCertificate>
#include <QSslKey>
#include <QDebug>
#include <QThreadPool>
#include "appthread.h"

class AppTcpClient : public QObject
{
    Q_OBJECT

    QSslSocket *socket;
    QSslKey key;
    QSslCertificate cert;

public:
    explicit AppTcpClient(QObject *parent = nullptr);
    void setSocket(int socketDescriptor);
    QSslSocket* getSocket();
    void setUp();

    enum {
            Authorize = 1,
            StartAdmin,
            AddEmpStart,
            EditEmpStart,
            AddEmployee,
            EditEmployee,
            DeleteEmployee,
            StartObserver,
            TypeForDevice,
            ReceiveTemp,
            ChangeAccept,
            CloseUser,
            } AppQuery;

signals:
    void finished();
    void socketToDelete(QSslSocket*);
    void thisIsClient(QSslSocket*);

public slots:
    void connected();
    void disconnected();
    void readyRead();
    void ThreadResult(QJsonDocument);
    void ThreadResultForDevice(int);
};

#endif // APPTCPCLIENT_H
