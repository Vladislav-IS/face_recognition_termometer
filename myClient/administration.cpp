#include "administration.h"
#include "ui_administration.h"

Administration::Administration(int id_user, QWidget *parent) : QMainWindow(parent), ui(new Ui::Administration)
{
    ui->setupUi(this);
    m_id_user = id_user;
    filter = new QSortFilterProxyModel;
    employees = new QStandardItemModel;
    ui->lineEdit->setPlaceholderText("Введите критерий поиска");
    employees->insertColumns(0, 8);
    employees->setHeaderData(1, Qt::Horizontal, "ФИО");
    employees->setHeaderData(2, Qt::Horizontal, "Отдел");
    employees->setHeaderData(3, Qt::Horizontal, "Должность");
    employees->setHeaderData(4, Qt::Horizontal, "Статус в системе");
    employees->setHeaderData(5, Qt::Horizontal, "Логин");
    employees->setHeaderData(6, Qt::Horizontal, "Пароль");
    ui->comboBox->addItem(tr("Все столбцы"));
    ui->comboBox->addItem(tr("ФИО"));
    ui->comboBox->addItem(tr("Отдел"));
    ui->comboBox->addItem(tr("Статус в системе"));
    connect(this,SIGNAL(writeToServer(QJsonDocument)),ServerConnector::getInstance(),SLOT(writeToServer(QJsonDocument)));
    connect(this, SIGNAL(adminStart()), ServerConnector::getInstance(), SLOT(adminSender()));
    connect(this,SIGNAL(deleteEmp()),ServerConnector::getInstance(), SLOT(deleteEmployee()));
    connect(this,SIGNAL(adminEnd()),ServerConnector::getInstance(), SLOT(endWorkAdmin()));
    connect(ServerConnector::getInstance(),SIGNAL(sockError()),this,SLOT(errorInterface()));
    emit adminStart();
    ui->tableView->setModel(employees);
    ui->tableView->hideColumn(0);
    ui->tableView->hideColumn(7);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    for (int col=2;col<7;col++)
        ui->tableView->horizontalHeader()->setSectionResizeMode(col, QHeaderView::ResizeToContents);
    ui->imgLabel->setStyleSheet("QLabel {"
                                 "border-style: solid;"
                                 "border-width: 1px;"
                                 "border-color: black; "
                                 "}");
    connect(ui->lineEdit, &QLineEdit::textChanged,this, &Administration::filterRegExpChanged);
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),this, &Administration::filterColumnChanged);
    filter->setSourceModel(employees);
    filterColumnChanged();
}

void Administration::errorInterface()
{
    this->~Administration();
}

Administration::~Administration()
{
    delete ui;
}

void Administration::closeEvent(QCloseEvent*)
{
   emit adminEnd();
}

void Administration::adminStartToWrite()
{
    QJsonObject obj;
    obj.insert("type", StartAdmin);
    QJsonDocument doc;
    doc.setObject(obj);
    emit writeToServer(doc);
}


void Administration::on_tableView_clicked(const QModelIndex &index)
{
    QPixmap p(employees->data(employees->index(index.row(),7)).toString());
    ui->imgLabel->setPixmap(p.scaled(ui->imgLabel->width(), ui->imgLabel->height()));
}

void Administration::getData(int id_employee, QString employee_name, QString post, QString department, QString login, QString password, QString status, QString link)//, QPixmap img)
{
    employees->insertRow(employees->rowCount());
    employees->setData(employees->index(employees->rowCount()-1,1),employee_name);
    employees->setData(employees->index(employees->rowCount()-1,2), department);
    employees->setData(employees->index(employees->rowCount()-1,3),post);
    if (status=="")
    {
        employees->setData(employees->index(employees->rowCount()-1,4),"");
        employees->setData(employees->index(employees->rowCount()-1,5),"");
        employees->setData(employees->index(employees->rowCount()-1,6),"");
    }
    else
    {
        employees->setData(employees->index(employees->rowCount()-1,4),status);
        employees->setData(employees->index(employees->rowCount()-1,5),login);
        employees->setData(employees->index(employees->rowCount()-1,6),password);
    }
    employees->setData(employees->index(employees->rowCount()-1,0),id_employee);
    employees->setData(employees->index(employees->rowCount()-1,7),link);
    filter->setSourceModel(employees);
    ui->tableView->setModel(employees);
    //filterColumnChanged();
}

void Administration::filterColumnChanged()
{
   if (ui->comboBox->currentIndex()==1)
    filter->setFilterKeyColumn(1);
   else if (ui->comboBox->currentIndex()==2)
       filter->setFilterKeyColumn(2);
   else if (ui->comboBox->currentIndex()==3)
       filter->setFilterKeyColumn(4);
   else if (ui->comboBox->currentIndex()==0)
       filter->setFilterKeyColumn(-1);
    qDebug()<<filter->rowCount();
        ui->tableView->setModel(filter);
}

void Administration::filterRegExpChanged()
{//slot of reading values from QLineEdit search
    QRegExp regExp(ui->lineEdit->text(),Qt::CaseSensitive , QRegExp::FixedString);//we choose type of letters (caps or not) and type of value we write (fixed string)
    filter->setFilterRegExp(regExp);
    qDebug()<<regExp<<filter->rowCount();
    ui->tableView->setModel(filter);
}

void Administration::on_addButton_clicked()
{
    AddEmpWindow *add = new AddEmpWindow("Добавление пользователя", "", "", "", "", "", "", "", -1);
    connect(add,SIGNAL(refresh()),this,SLOT(updateModel()));
    add->show();
}

void Administration::updateModel()
{
    employees->clear();
    employees->insertColumns(0, 8);
    employees->setHeaderData(1, Qt::Horizontal, "ФИО");
    employees->setHeaderData(2, Qt::Horizontal, "Отдел");
    employees->setHeaderData(3, Qt::Horizontal, "Должность");
    employees->setHeaderData(4, Qt::Horizontal, "Статус в системе");
    employees->setHeaderData(5, Qt::Horizontal, "Логин");
    employees->setHeaderData(6, Qt::Horizontal, "Пароль");
    emit adminStart();
    ui->comboBox->setCurrentIndex(0);
    ui->tableView->setModel(employees);
    ui->tableView->hideColumn(0);
    ui->tableView->hideColumn(7);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    for (int col=2;col<7;col++)
        ui->tableView->horizontalHeader()->setSectionResizeMode(col, QHeaderView::ResizeToContents);
    ui->imgLabel->clear();
    ui->imgLabel->setText("Нет фото");
}

void Administration::on_editButton_clicked()
{
    if (employees->index(ui->tableView->currentIndex().row(), ui->tableView->currentIndex().column()).row() == -1)
    {
        qDebug()<<ui->tableView->currentIndex();
        QMessageBox::warning(this, "Ошибка!", "Вы не выбрали сотрудника!");
    }
    else
    {
    QString employee_name =  employees->data(employees->index(ui->tableView->currentIndex().row(),1)).toString();
    QString dep =  employees->data(employees->index(ui->tableView->currentIndex().row(),2)).toString();
    QString post =  employees->data(employees->index(ui->tableView->currentIndex().row(),3)).toString();
    QString status =  employees->data(employees->index(ui->tableView->currentIndex().row(),4)).toString();
    QString login =  employees->data(employees->index(ui->tableView->currentIndex().row(),5)).toString();
    QString pass =  employees->data(employees->index(ui->tableView->currentIndex().row(),6)).toString();
    QString link =  employees->data(employees->index(ui->tableView->currentIndex().row(),7)).toString();
    int id =  employees->data(employees->index(ui->tableView->currentIndex().row(),0)).toInt();

    qDebug()<<employees->data(employees->index(ui->tableView->currentIndex().row(),7)).toString()<<employees->data(employees->index(ui->tableView->currentIndex().row(),0)).toInt();

    EditEmpWindow *add = new EditEmpWindow("Редактирование пользователя", employee_name, dep, post, status, login, pass, link, id);
    connect(add,SIGNAL(refresh()),this,SLOT(updateModel()));
    add->show();
    }
}

void Administration::on_deleteButton_clicked()
{
    if (employees->index(ui->tableView->currentIndex().row(), ui->tableView->currentIndex().column()).row() == -1)
    {
        qDebug()<<ui->tableView->currentIndex();
        QMessageBox::warning(this, "Ошибка!", "Вы не выбрали сотрудника!");
    }
    else
    {
        emit deleteEmp();
    }
}

void Administration::dataToDelete()
{
    qDebug()<<"asaaaaaaaaaaaaaaaaa";
    QJsonObject obj;
    obj.insert("type", DeleteEmployee);
    QJsonObject obj1;
    obj1.insert("id_emp", employees->data(employees->index(ui->tableView->currentIndex().row(),0)).toInt());
    obj.insert("main", obj1);
    QJsonDocument doc;
    doc.setObject(obj);
    emit writeToServer(doc);
}

void Administration::idEndingAdmin()
{
    QJsonObject obj;
    QJsonObject obj1;
    obj1.insert("id_user", m_id_user);
    obj.insert("main", obj1);
    obj.insert("type", CloseUser);
    QJsonDocument doc;
    doc.setObject(obj);
    emit writeToServer(doc);
}
