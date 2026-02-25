#ifndef SERVERCONNECTOR_H
#define SERVERCONNECTOR_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMainWindow>
#include <QMessageBox>
#include <QSslSocket>
#include <QSslCertificate>
#include <QSslKey>
#include <QFile>

class ServerConnector : public QObject
{
    Q_OBJECT

    ServerConnector();
    QSslSocket *socket;
    QObject *clientSender;
    QSslKey key;
    QSslCertificate cert;
    QByteArray byte_arr;

public:
    static ServerConnector* getInstance();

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

    typedef enum {
        NormTemp = 1,
        HighTemp,
        LowTemp,
    } Temp;

signals:
    void sockError();

public slots:
    void connectToServer();
    void writeToServer(QJsonDocument);
    void observSender();
    void adminSender();
    void addEmpSender();
    void addEmpData();
    void editEmpSender();
    void editEmpData();
    void deleteEmployee();
    void observerSender();
    void changeAccept();
    void endWorkAdmin();
    void endWorkObserver();
    void connected();
    void readyRead();
    void disconnected();
    void error(QAbstractSocket::SocketError);
};

#endif // SERVERCONNECTOR_H
