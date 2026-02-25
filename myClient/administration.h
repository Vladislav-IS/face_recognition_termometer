#ifndef ADMINISTRATION_H
#define ADMINISTRATION_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QMessageBox>
#include <QTime>
#include <QShortcut>
#include "serverconnector.h"
#include <QShortcut>
#include <QSortFilterProxyModel>
#include "addempwindow.h"
#include "editempwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Administration; }
QT_END_NAMESPACE

class Administration : public QMainWindow
{
    Q_OBJECT

    Ui::Administration *ui;

    QStandardItemModel *employees;
    QSortFilterProxyModel *filter;
    int m_id_user;
    void closeEvent(QCloseEvent*);

public:
    explicit Administration(int id_user, QWidget *parent = nullptr);
    ~Administration();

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
    void adminStart();
    void writeToServer(QJsonDocument);
    void deleteEmp();
    void adminEnd();

public slots:
    void adminStartToWrite();
    void errorInterface();
    void getData(int, QString, QString, QString, QString, QString, QString, QString);//, QPixmap);
    void on_tableView_clicked(const QModelIndex &index);
    void filterColumnChanged();
    void filterRegExpChanged();
    void updateModel();
    void dataToDelete();
    void idEndingAdmin();
//    void refresh();

//public slots:
//    void closeEvent(QCloseEvent*);
//    void addBasket(int);
//    void sumPrice();
//    void deleteBasket();

//private slots:
//
//    void filterRegExpChanged();
//    void getWayPay(QString);
//    void getDrug(int, QString, QString, QString, QString, int, int);
//    void getCheck(int, QString);
//    void on_addButton_clicked();
//    void on_delButton_clicked();
//    void on_okButton_clicked();
//    void checkToWriteProvisor();
//    void startToWriteProvisor();
//    void endToWriteProvisor();
//    void on_freshButton_clicked();

private slots:
    void on_addButton_clicked();
    void on_editButton_clicked();
    void on_deleteButton_clicked();
};

#endif // ADMINISTRATION_H
