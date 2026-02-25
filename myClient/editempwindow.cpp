#include "editempwindow.h"

EditEmpWindow::EditEmpWindow(QString winTitle,
                           QString old_name,
                           QString old_dep,
                           QString old_post,
                           QString old_status,
                           QString old_login,
                           QString old_pass,
                           QString old_link,
                           int id_emp,
                           QWidget *parent) : QWidget(parent)
{
     id_employee = id_emp;
     title = new QLabel(winTitle);
     surname = new QLabel("Фамилия");
     name = new QLabel("Имя");
     lastname = new QLabel("Отчество");
     department = new QLabel("Отдел");
     post = new QLabel("Должность");
     photo_link = new QLabel("Путь до фото");
     info = new QLabel("Если хотите предоставить сотруднику доступ к системе, заполните поля ниже. Если нет, оставьте поля ниже пустыми.");
     statusBox = new QComboBox;
     statusBox->addItem(tr("Нет статуса"));
     statuses << QString("Нет статуса");
     connect(this,SIGNAL(writeToServer(QJsonDocument)),ServerConnector::getInstance(),SLOT(writeToServer(QJsonDocument)));
     connect(this, SIGNAL(editEmpStart()), ServerConnector::getInstance(), SLOT(editEmpSender()));
     connect(ServerConnector::getInstance(),SIGNAL(sockError()),this,SLOT(errorInterface()));
     connect(this,SIGNAL(prepareToSendData()),ServerConnector::getInstance(), SLOT(editEmpData()));
     emit editEmpStart();
     login = new QLabel("Логин");
     pass = new QLabel("Пароль");
     surnameEdit = new QLineEdit;
     nameEdit = new QLineEdit;
     lastnameEdit = new QLineEdit;
     postEdit = new QLineEdit;
     depEdit = new QLineEdit;
     loginEdit = new QLineEdit;
     passEdit = new QLineEdit;
     linkEdit = new QLineEdit;

     ok = new QPushButton("OK");
     cancel = new QPushButton("Отмена");
     connect(cancel, SIGNAL(clicked()), this, SLOT(close()));
     connect(ok, SIGNAL(clicked()), this, SLOT(editEmployeeSlot()));

     QHBoxLayout *l0 = new QHBoxLayout;
     QHBoxLayout *l1 = new QHBoxLayout;
     QHBoxLayout *l2 = new QHBoxLayout;
     QHBoxLayout *l3 = new QHBoxLayout;
     QHBoxLayout *l4 = new QHBoxLayout;
     QHBoxLayout *l5 = new QHBoxLayout;
     QHBoxLayout *l6 = new QHBoxLayout;
     QHBoxLayout *l7 = new QHBoxLayout;
     QHBoxLayout *l8 = new QHBoxLayout;
     QHBoxLayout *l9 = new QHBoxLayout;

     if (old_name.length()>0)
     {
     QStringList fullname = old_name.split(" ");
     surnameEdit->setText(fullname[0]);
     nameEdit->setText(fullname[1]);
     lastnameEdit->setText(fullname[2]);
     }

     postEdit->setText(old_post);
     depEdit->setText(old_dep);
     old = old_status;
     old_l = old_login;
     old_p = old_pass;
     linkEdit->setText(old_link);

     connect(statusBox,SIGNAL(currentIndexChanged(int)),this,SLOT(activateLogPass(int)));

     l0->addStretch(); l0->addWidget(title); l0->addStretch();
     l1->addWidget(surname); l1->addWidget(surnameEdit);
     l2->addWidget(name); l2->addWidget(nameEdit);
     l3->addWidget(lastname); l3->addWidget(lastnameEdit);
     l4->addWidget(department); l4->addWidget(depEdit);
     l5->addWidget(post); l5->addWidget(postEdit);
     l6->addWidget(photo_link); l6->addWidget(linkEdit);
     l7->addWidget(login); l7->addWidget(loginEdit);
     l8->addWidget(pass); l8->addWidget(passEdit);
     l8->addWidget(ok); l8->addWidget(cancel);

     QVBoxLayout *vl = new QVBoxLayout;
     vl->addLayout(l0);
     vl->addLayout(l1);
     vl->addLayout(l2);
     vl->addLayout(l3);
     vl->addLayout(l4);
     vl->addLayout(l5);
     vl->addLayout(l6);
     vl->addWidget(info);
     vl->addWidget(statusBox);
     vl->addLayout(l7);
     vl->addLayout(l8);
     vl->addLayout(l9);
     setLayout(vl);
}

void EditEmpWindow::errorInterface()
{
    this->~EditEmpWindow();
}

EditEmpWindow::~EditEmpWindow()
{

}

void EditEmpWindow::editEmpStartToWrite()
{
    QJsonObject obj;
    obj.insert("type", EditEmpStart);
    QJsonDocument doc;
    doc.setObject(obj);
    emit writeToServer(doc);
}

void EditEmpWindow::getEditData(QString status)
{
    statusBox->addItem(status);
    statuses << QString(status);
    qDebug()<<statuses;
    if (old=="")
    {
        statusBox->setCurrentIndex(0);
        passEdit->setEnabled(false);
        loginEdit->setEnabled(false);
    }
    else
    {
    statusBox->setCurrentIndex(statuses.indexOf(old));
    qDebug()<<statuses;
    loginEdit->setText(old_l);
    passEdit->setText(old_p);
    }
}

void EditEmpWindow::activateLogPass(int index)
{
    qDebug()<<index;
    if (index!=0)
    {
        loginEdit->setEnabled(true);
        passEdit->setEnabled(true);
    }
    else
    {
        loginEdit->clear();
        passEdit->clear();
        loginEdit->setEnabled(false);
        passEdit->setEnabled(false);
    }
}

void EditEmpWindow::editEmployeeSlot()
{
    if (surnameEdit->text().length()>0 &&
        nameEdit->text().length()>0 &&
        lastnameEdit->text().length()>0 &&
        depEdit->text().length()>0 &&
        postEdit->text().length()>0 &&
        linkEdit->text().length()>0 &&
        (loginEdit->text().length()>0 or !loginEdit->isEnabled()) &&
        (passEdit->text().length()>0 or !passEdit->isEnabled()))
    {
        emit prepareToSendData();
    }
    else
        QMessageBox::warning(0, title->text(), "Не все данные заполнены!");
}

void EditEmpWindow::editEmpWrite()
{
    QJsonObject obj1;
    obj1.insert("employee_name", surnameEdit->text()+" "+nameEdit->text()+" "+lastnameEdit->text());
    obj1.insert("dep",depEdit->text());
    obj1.insert("post", postEdit->text());
    obj1.insert("status",statusBox->currentText());
    obj1.insert("login", loginEdit->text());
    obj1.insert("pass",passEdit->text());
    obj1.insert("photo_link",linkEdit->text());
    obj1.insert("id_employee", id_employee);
    QJsonObject obj;
    obj.insert("type", EditEmployee);
    obj.insert("main", obj1);
    QJsonDocument doc;
    doc.setObject(obj);
    emit writeToServer(doc);
}

void EditEmpWindow::editIsCorrect(int x)
{
    if (x==-1)
        QMessageBox::warning(0, title->text(), "Пользовтель с таким логином уже существует!");
    else
    {
        QMessageBox::information(0, title->text(), "Операция выполнена!");
        emit refresh();
    }
}
