#include "apptcpclient.h"

AppTcpClient::AppTcpClient(QObject *parent) : QObject(parent)
{
    QThreadPool::globalInstance()->setMaxThreadCount(3);
    setUp();
}

void AppTcpClient::setSocket(int socketDescriptor)
{
    socket = new QSslSocket(this);
    socket->setSocketDescriptor(socketDescriptor);
    //socket->setPrivateKey(key);
    //socket->setLocalCertificate(cert);
    //socket->addCaCertificates("d://Projects/certificates/blue_ca.pem");
    //socket->setPeerVerifyMode(QSslSocket::VerifyPeer);
    //socket->startServerEncryption();
    connect(socket, SIGNAL(connected()), this, SLOT(connected()));
    connect(socket, SIGNAL(disconnected()), this, SLOT(disconnected()));
    connect(socket, SIGNAL(readyRead()), this, SLOT(readyRead()));
    emit connected();
}

void AppTcpClient::connected()
{
    qDebug() << "Client connected" << socket->socketDescriptor();
}

void AppTcpClient::disconnected()
{
    qDebug() << "Client disconnected";
    qDebug()<<socket->errorString();
    emit socketToDelete(socket);
}

void AppTcpClient::readyRead()
{
    AppThread *thread = new AppThread(this);
    QByteArray byteArray = socket->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(byteArray);
    if (doc.object().value("type") == Authorize)
        emit thisIsClient(socket);
    thread->getByteArray(byteArray);
    thread->setAutoDelete(false);
    connect(thread, &AppThread::signalResult, this, &AppTcpClient::ThreadResult, Qt::QueuedConnection);
    connect(thread, &AppThread::signalResultForDevice, this, &AppTcpClient::ThreadResultForDevice, Qt::QueuedConnection);
    connect(this, &AppTcpClient::finished, thread, &AppThread::deleteLater);
    QThreadPool::globalInstance()->start(thread);
}

void AppTcpClient::ThreadResult(QJsonDocument str)
{
    socket->write(str.toJson());
    qDebug()<<"Sent "<<str;
    emit finished();
}

QSslSocket* AppTcpClient::getSocket()
{
    return socket;
}

void AppTcpClient::ThreadResultForDevice(int flag)
{
    for (int c=0;c<25;c++)
    {
        socket->write(QByteArray::number(flag));
    }
    qDebug()<<"Sent "<<flag;
    emit finished();
}

void AppTcpClient::setUp()
{
    QFile file_key("d://Projects/certificates/red_local.key");
    file_key.open(QIODevice::ReadOnly);
    key = QSslKey(file_key.readAll(),QSsl::Rsa);
    file_key.close();

    QFile file_cert("d://Projects/certificates/red_local.pem");
    file_cert.open(QIODevice::ReadOnly);
    cert = QSslCertificate(file_cert.readAll());
    file_cert.close();
}
