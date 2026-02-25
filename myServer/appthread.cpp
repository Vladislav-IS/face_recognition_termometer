#include "appthread.h"

#include "appthread.h"

AppThread::AppThread(QObject *parent)
{
    connect(this, &AppThread::signalSetBuff, DBConnector::getInstance(), &DBConnector::setBuff);
}

void AppThread::getByteArray(QByteArray buff)
{
    buffByte = buff;
}

void AppThread::getId(QString _id)
{
    id = _id;

}

void AppThread::run()
{
    emit signalSetBuff(buffByte);
}

void AppThread::resultQuery(QJsonObject res)
{
    QJsonDocument json;
    json.setObject(res);
    emit signalResult(json);
}

void AppThread::resultForDevice(int flag)
{
    emit signalResultForDevice(flag);
}
