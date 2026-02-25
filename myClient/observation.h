#ifndef OBSERVATION_H
#define OBSERVATION_H

#include <QMainWindow>
#include <QObject>
#include <QDebug>
#include <QTime>
#include <QDate>
#include "serverconnector.h"
#include <QBuffer>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

QT_BEGIN_NAMESPACE
namespace Ui { class Observation; }
QT_END_NAMESPACE

class Observation : public QMainWindow
{
    Q_OBJECT

    QStandardItemModel *employees;
    QSortFilterProxyModel *filter;
    int m_id_user;
    void closeEvent(QCloseEvent*);

public:
    explicit Observation(int id_user, QWidget *parent = nullptr);
    ~Observation();

    typedef enum {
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

    QJsonValue jsonValueFromPixmap(QPixmap &p);

signals:
    void observerStart();
    void connectToServer();
    void obsWriteToServer(QJsonDocument);
    void observationSender();
    void xwriteToServer(QJsonDocument);
    void changeAccept();
    void observerEnd();

private slots:
    void errorInterface();
    void on_pushButton_clicked();
    void dataToChange();
    void updateModel();
    void getResult(QString);
    void observerStartToWrite();
    void getObsData(int,QString,QString,QString,QString,QString,QString,double);
    void employeeArrived(QString,QString,QString,double,int,QString,QPixmap);
    void on_pushButton_2_clicked();
    void idEndingObserver();

private:
    Ui::Observation *ui;

};

#endif // OBSERVATION_H
