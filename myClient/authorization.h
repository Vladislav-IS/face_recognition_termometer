#ifndef AUTHORIZATION_H
#define AUTHORIZATION_H

#include <QWidget>
#include <QDebug>
#include <QTime>
#include <QDate>
#include "serverconnector.h"
#include "observation.h"
#include "administration.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Authorization; }
QT_END_NAMESPACE

class Authorization : public QWidget
{
    Q_OBJECT

public:
    Authorization(QWidget *parent = nullptr);
    ~Authorization();
    QString getResult();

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
    void connectToServer();
    void writeToServer(QJsonDocument);

private slots:
    void on_cancel_clicked();
    void on_next_clicked();
    void dataToWrite();
    void getResult(int, int);

private:
    Ui::Authorization *ui;

public slots:
    void errorInterface();
};
#endif // AUTHORIZATION_H
