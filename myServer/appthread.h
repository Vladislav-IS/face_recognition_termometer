#ifndef APPTHREAD_H
#define APPTHREAD_H

#include <QDebug>
#include <QObject>
#include <QRunnable>
#include <QByteArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QFile>
#include <QtSql>
#include "dbconnector.h"

class AppThread : public QObject, public QRunnable
{
    Q_OBJECT

    QByteArray buffByte;
    QSqlDatabase db;
    QString id;

public:
    AppThread(QObject * parent = nullptr);
    void getByteArray(QByteArray buff);
    void getId(QString _id);

protected:
    void run();

signals:
    void signalResult(QJsonDocument);
    void signalResultForDevice(int);
    void signalSetBuff(QByteArray);

public slots:
    void resultQuery(QJsonObject);
    void resultForDevice(int);

};


#endif // APPTHREAD_H
