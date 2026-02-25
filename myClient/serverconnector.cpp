#include "serverconnector.h"
#include <QDebug>

ServerConnector::ServerConnector()
{

}

void ServerConnector::error(QAbstractSocket::SocketError)
{
    QMessageBox::critical(static_cast<QMainWindow*>(clientSender), "Ошибка!", "Произошла ошибка подключения!");
    emit sockError();
}

ServerConnector* ServerConnector::getInstance()
{
    static ServerConnector net;
    return &net;
}

void ServerConnector::connectToServer()
{
    socket = new QSslSocket(this);
    //socket->setPrivateKey("d://Projects/certificates/blue_local.key");
    //socket->setLocalCertificate("d://Projects/certificates/blue_local.pem");
    //socket->setPeerVerifyMode(QSslSocket::VerifyNone);
    //socket->connectToHostEncrypted("localhost",2323);
    socket->connectToHost("localhost",2323);
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    connect(socket, SIGNAL(connected()),this, SLOT(connected()));
    connect(socket,SIGNAL(disconnected()),this,SLOT(disconnected()));
    connect(socket,SIGNAL(readyRead()),this,SLOT(readyRead()));
    connect(socket,SIGNAL(error(QAbstractSocket::SocketError)),this,SLOT(error(QAbstractSocket::SocketError)));
}

void ServerConnector::connected()
{
    qDebug() << "Client connected";
    QMetaObject::invokeMethod(clientSender, "dataToWrite", Qt::AutoConnection);
}

void ServerConnector::writeToServer(QJsonDocument doc)
{
    qDebug() << "ee";
    socket->write(doc.toJson());
}

void ServerConnector::disconnected()
{
    qDebug()<<"Client disconnected";
}

void ServerConnector::readyRead()
{
    byte_arr.append(socket->readAll());
    QJsonDocument doc = QJsonDocument::fromJson(byte_arr);
    if (!doc.isNull())
    {
        qDebug()<<doc;
        int type = doc.object().value("type").toInt();
        switch (type)
        {
        case Authorize:
        {
            QJsonObject obj = doc.object().value("main").toObject();
            int typeWork = obj.value("userType").toInt();
            int id_user = obj.value("id_user").toInt();
            QMetaObject::invokeMethod(clientSender,"getResult",Qt::AutoConnection,Q_ARG(int,typeWork),Q_ARG(int,id_user));
            break;
        }
        case StartAdmin:
        {
            QJsonObject objMain = doc.object().value("main").toObject();
            QJsonArray arr = objMain.value("data").toArray();
            while (!arr.isEmpty())
            {
                QJsonObject obj = arr.at(0).toObject();
                int id_employee = obj.value("id_employee").toInt();
                QString employee_name = obj.value("employee_name").toString();
                QString post = obj.value("post").toString();
                QString department = obj.value("department").toString();
                QString login = obj.value("login").toString();
                QString password = obj.value("password").toString();
                QString status = obj.value("status").toString();
                QString photo_link = obj.value("photo_link").toString();
        //auto const encoded = obj.value("photo").toString().toLatin1();
        //QPixmap p;
        //p.loadFromData(QByteArray::fromBase64(encoded), "JPG");
        //QImage img = p.toImage();
                arr.removeAt(0);
                QMetaObject::invokeMethod(clientSender,"getData",Qt::AutoConnection,Q_ARG(int, id_employee),
                                  Q_ARG(QString, employee_name),
                                  Q_ARG(QString,post),
                                  Q_ARG(QString, department),
                                  Q_ARG(QString,login),
                                  Q_ARG(QString,password),
                                  Q_ARG(QString,status),
                                  Q_ARG(QString, photo_link));
            }
            break;
        }
        case AddEmpStart:
        {
        //qDebug()<<"okk";
            QJsonObject objMain = doc.object().value("main").toObject();
            QJsonArray arr = objMain.value("data").toArray();
            while (!arr.isEmpty())
            {
                QJsonObject obj = arr.at(0).toObject();
                QString status = obj.value("status").toString();
                arr.removeAt(0);
                qDebug()<<"ok";
                QMetaObject::invokeMethod(clientSender,"getAddData",Qt::AutoConnection,Q_ARG(QString, status));
            }
            break;
        }
        case EditEmpStart:
        {
        //qDebug()<<"okk";
            QJsonObject objMain = doc.object().value("main").toObject();
            QJsonArray arr = objMain.value("data").toArray();
            while (!arr.isEmpty())
            {
                QJsonObject obj = arr.at(0).toObject();
                QString status = obj.value("status").toString();
                arr.removeAt(0);
                qDebug()<<"ok";
                QMetaObject::invokeMethod(clientSender,"getEditData",Qt::AutoConnection,Q_ARG(QString, status));
            }
            break;
        }
        case AddEmployee:
        {
            QJsonObject objMain = doc.object().value("main").toObject();
            int id_employee = objMain.value("id_employee").toInt();
            QMetaObject::invokeMethod(clientSender, "addIsCorrect",Qt::AutoConnection,Q_ARG(int, id_employee));
            break;
        }
        case EditEmployee:
        {
            QJsonObject objMain = doc.object().value("main").toObject();
            int id_employee = objMain.value("id_employee").toInt();
            QMetaObject::invokeMethod(clientSender, "editIsCorrect",Qt::AutoConnection,Q_ARG(int, id_employee));
            break;
        }
        case DeleteEmployee:
        {
            QJsonObject objMain = doc.object().value("main").toObject();
            int id_employee = objMain.value("id_employee").toInt();
            QMetaObject::invokeMethod(clientSender, "updateModel", Qt::AutoConnection);
            break;
        }
        case StartObserver:
        {
            QJsonObject objMain = doc.object().value("main").toObject();
            QJsonArray arr = objMain.value("data").toArray();
            while (!arr.isEmpty())
            {
                QJsonObject obj = arr.at(0).toObject();
                int id_journal = obj.value("id_journal").toInt();
                QString employee_name = obj.value("employee_name").toString();
                QString post = obj.value("post").toString();
                QString department = obj.value("department").toString();
                QString date = obj.value("date").toString();
                QString time = obj.value("time").toString();
                QString dopusk = obj.value("dopusk").toString();
                double temp = obj.value("temp").toDouble();
        //auto const encoded = obj.value("photo").toString().toLatin1();
        //QPixmap p;
        //p.loadFromData(QByteArray::fromBase64(encoded), "JPG");
        //QImage img = p.toImage();
                arr.removeAt(0);
                QMetaObject::invokeMethod(clientSender,"getObsData",Qt::AutoConnection,Q_ARG(int, id_journal),
                                  Q_ARG(QString, employee_name),
                                  Q_ARG(QString,post),
                                  Q_ARG(QString, department),
                                  Q_ARG(QString,date),
                                  Q_ARG(QString,time),
                                  Q_ARG(QString,dopusk),
                                  Q_ARG(double,temp));
             }
             break;
        }
        case ChangeAccept:
        {
             QJsonObject objMain = doc.object().value("main").toObject();
             int id_journal = objMain.value("id_journal").toInt();
             QMetaObject::invokeMethod(clientSender, "updateModel", Qt::AutoConnection);
             break;
        }
        case ReceiveTemp:
        {
            QJsonObject objMain = doc.object().value("main").toObject();
            QString employee_name = objMain.value("employee_name").toString();
            QString post = objMain.value("post").toString();
            QString dep = objMain.value("department").toString();
            double temp = objMain.value("temp").toDouble();
            int is_temp_norm = objMain.value("is_temp_norm").toInt();
            QString photo_link = objMain.value("photo_link").toString();
            auto const photo = objMain.value("photo").toString().toLatin1();
            QPixmap p;
            p.loadFromData(QByteArray::fromBase64(photo), "JPEG");
            QMetaObject::invokeMethod(clientSender, "employeeArrived", Qt::AutoConnection,
                                  Q_ARG(QString, employee_name),
                                  Q_ARG(QString,post),
                                  Q_ARG(QString, dep),
                                  Q_ARG(double,temp),
                                  Q_ARG(int,is_temp_norm),
                                  Q_ARG(QString,photo_link),
                                  Q_ARG(QPixmap,p));
         break;
         }
        default:
            break;
        }
        byte_arr.clear();
    }
}

void ServerConnector::observSender()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "xdataToWrite", Qt::AutoConnection);
}

void ServerConnector::adminSender()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "adminStartToWrite", Qt::AutoConnection);
}

void ServerConnector::addEmpSender()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "addEmpStartToWrite", Qt::AutoConnection);
}

void ServerConnector::addEmpData()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "addEmpWrite", Qt::AutoConnection);
}

void ServerConnector::editEmpSender()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "editEmpStartToWrite", Qt::AutoConnection);
}

void ServerConnector::editEmpData()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "editEmpWrite", Qt::AutoConnection);
}

void ServerConnector::deleteEmployee()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "dataToDelete", Qt::AutoConnection);
}

void ServerConnector::observerSender()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<< clientSender;
    QMetaObject::invokeMethod(clientSender, "observerStartToWrite", Qt::AutoConnection);
}

void ServerConnector::changeAccept()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "dataToChange", Qt::AutoConnection);
}

void ServerConnector::endWorkAdmin()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "idEndingAdmin", Qt::AutoConnection);
}

void ServerConnector::endWorkObserver()
{
    clientSender = sender();
    qDebug()<<"sender="<<sender()<<" "<<clientSender;
    QMetaObject::invokeMethod(clientSender, "idEndingObserver", Qt::AutoConnection);
}
