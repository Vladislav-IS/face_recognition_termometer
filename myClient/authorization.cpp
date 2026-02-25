#include "authorization.h"
#include "ui_authorization.h"

Authorization::Authorization(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Authorization)
{
    ui->setupUi(this);
    ui->passEdit->setEchoMode(QLineEdit::Password);
    connect(this, SIGNAL(connectToServer()), ServerConnector::getInstance(), SLOT(connectToServer()));
    connect(this,SIGNAL(writeToServer(QJsonDocument)),ServerConnector::getInstance(),SLOT(writeToServer(QJsonDocument)));
    connect(ServerConnector::getInstance(),SIGNAL(sockError()),this,SLOT(errorInterface()));
}

void Authorization::errorInterface()
{
    this->~Authorization();
}

Authorization::~Authorization()
{
    delete ui;
}

void Authorization::on_cancel_clicked()
{//slot of clicking on Cancel
    this->~Authorization();
}

void Authorization::on_next_clicked()
{//slot of clicking on OK
    if (ui->loginEdit->text().length() == 0 or ui->passEdit->text().length() == 0)
        ui->comment->setText("Введите логин или пароль");
    else
    {
        emit connectToServer();
    }
}

void Authorization::dataToWrite()
{
    QJsonObject obj1;
    obj1.insert("login", ui->loginEdit->text());
    obj1.insert("pass", ui->passEdit->text());
    QJsonObject obj;
    obj.insert("type", Authorize);
    obj.insert("main",obj1);
    QJsonDocument doc;
    doc.setObject(obj);
    emit writeToServer(doc);
}

void Authorization::getResult(int typeWork, int id_user)
{
    switch(typeWork)
    {
    case -1:
    {
        ui->comment->setText("Неправильный логин или пароль");
        break;
    }
    case 1:
    {
        Observation *ob = new Observation(id_user);
        ob->show();
        close();
        break;
    }
    case 2:
    {
         Administration *admin = new Administration(id_user);
         admin->show();
         close();
         break;
    }
    }
}


