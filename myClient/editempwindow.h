#ifndef EDITEMPWINDOW_H
#define EDITEMPWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>
#include "serverconnector.h"
#include <QMessageBox>

class EditEmpWindow : public QWidget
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

    QList<QString> statuses;
    QString old;
    QString old_l;
    QString old_p;

public:
    explicit EditEmpWindow(QString winTitle, QString old_name, QString old_dep, QString old_post, QString old_status, QString old_login, QString old_pass, QString old_link, int id_emp, QWidget *parent = nullptr);
    ~EditEmpWindow();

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
    void editEmpStart();
    void writeToServer(QJsonDocument);
    void prepareToSendData();
    void refresh();

public slots:
    void errorInterface();
    void editEmpStartToWrite();
    void getEditData(QString);
    void activateLogPass(int);
    void editEmployeeSlot();
    void editEmpWrite();
    void editIsCorrect(int);

};

#endif // EDITEMPWINDOW_H
