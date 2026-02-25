#ifndef ADDEMPWINDOW_H
#define ADDEMPWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>
#include "serverconnector.h"
#include <QMessageBox>

class AddEmpWindow : public QWidget
{
    Q_OBJECT

    QLabel *title;
    QLabel *surname;
    QLabel *name;
    QLabel *lastname;
    QLabel *department;
    QLabel *post;
    QLabel *info;
    QLabel *login;
    QLabel *pass;
    QLabel *photo_link;
    QComboBox *statusBox;
    QLineEdit *surnameEdit;
    QLineEdit *nameEdit;
    QLineEdit *lastnameEdit;
    QLineEdit *postEdit;
    QLineEdit *depEdit;
    QLineEdit *loginEdit;
    QLineEdit *passEdit;
    QLineEdit *linkEdit;
    int id_employee;

    QPushButton *ok;
    QPushButton *cancel;

public:
    explicit AddEmpWindow(QString winTitle, QString old_name, QString old_dep, QString old_post, QString old_status, QString old_login, QString old_pass, QString old_link, int id_emp, QWidget *parent = nullptr);
    ~AddEmpWindow();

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
    void addEmpStart();
    void writeToServer(QJsonDocument);
    void prepareToSendData();
    void refresh();

public slots:
    void errorInterface();
    void addEmpStartToWrite();
    void getAddData(QString);
    void activateLogPass(int);
    void addEmployeeSlot();
    void addEmpWrite();
    void addIsCorrect(int);

};

#endif // ADDEMPWINDOW_H
