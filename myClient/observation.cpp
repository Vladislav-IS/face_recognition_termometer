#include "observation.h"
#include "ui_observation.h"

Observation::Observation(int id_user, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Observation)
{
    ui->setupUi(this);
    m_id_user = id_user;
    filter = new QSortFilterProxyModel;
    employees = new QStandardItemModel;
    //ui->lineEdit->setPlaceholderText("Введите критерий поиска");
    employees->insertColumns(0, 8);
    employees->setHeaderData(1, Qt::Horizontal, "ФИО");
    employees->setHeaderData(2, Qt::Horizontal, "Отдел");
    employees->setHeaderData(3, Qt::Horizontal, "Должность");
    employees->setHeaderData(4, Qt::Horizontal, "Дата");
    employees->setHeaderData(5, Qt::Horizontal, "Время");
    employees->setHeaderData(6, Qt::Horizontal, "Температура");
    employees->setHeaderData(7, Qt::Horizontal, "Допуск к работе");
    connect(this,SIGNAL(obsWriteToServer(QJsonDocument)),ServerConnector::getInstance(),SLOT(writeToServer(QJsonDocument)));
    connect(this, SIGNAL(observerStart()), ServerConnector::getInstance(), SLOT(observerSender()));
    connect(this,SIGNAL(changeAccept()),ServerConnector::getInstance(), SLOT(changeAccept()));
    connect(this,SIGNAL(observerEnd()),ServerConnector::getInstance(), SLOT(endWorkObserver()));
    connect(ServerConnector::getInstance(),SIGNAL(sockError()),this,SLOT(errorInterface()));
    emit observerStart();
    ui->tableView->setModel(employees);
    ui->tableView->hideColumn(0);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    for (int col=2;col<7;col++)
        ui->tableView->horizontalHeader()->setSectionResizeMode(col, QHeaderView::ResizeToContents);

    ui->label->setStyleSheet("QLabel {"
                                 "border-style: solid;"
                                 "border-width: 1px;"
                                 "border-color: black; "
                                 "}");

    ui->label_2->setStyleSheet("QLabel {"
                                 "border-style: solid;"
                                 "border-width: 1px;"
                                 "border-color: black; "
                                 "}");
}

void Observation::observerStartToWrite()
{
    QJsonObject obj;
    obj.insert("type", StartObserver);
    QJsonDocument doc;
    doc.setObject(obj);
    emit obsWriteToServer(doc);
}

Observation::~Observation()
{
    delete ui;
}

void Observation::closeEvent(QCloseEvent*)
{
    emit observerEnd();
}

void Observation::errorInterface()
{
    this->~Observation();
}

void Observation::getObsData(int id_journal,QString employee_name,QString post,QString department,QString date,QString time,QString dopusk,double temp)
{
    employees->insertRow(employees->rowCount());
    employees->setData(employees->index(employees->rowCount()-1,1),employee_name);
    employees->setData(employees->index(employees->rowCount()-1,2), department);
    employees->setData(employees->index(employees->rowCount()-1,3),post);
    employees->setData(employees->index(employees->rowCount()-1,4),date);
    employees->setData(employees->index(employees->rowCount()-1,5),time);
    employees->setData(employees->index(employees->rowCount()-1,6),temp);
    employees->setData(employees->index(employees->rowCount()-1,7),dopusk);
    employees->setData(employees->index(employees->rowCount()-1,0),id_journal);

    filter->setSourceModel(employees);
    ui->tableView->setModel(employees);
}

void Observation::on_pushButton_clicked()
{
    ui->label->setText("Нет фото");
    ui->label_2->setText("Нет фото");
    ui->label_3->setText("ФИО");
    ui->label_4->setText("Отдел");
    ui->label_5->setText("Должность");
    ui->label_6->setText("Температура");
}

void Observation::dataToChange()
{
    QJsonObject obj;
    obj.insert("type", ChangeAccept);
    QJsonObject obj1;
    obj1.insert("id_journal", employees->data(employees->index(ui->tableView->currentIndex().row(),0)).toInt());
    obj.insert("main", obj1);
    QJsonDocument doc;
    doc.setObject(obj);
    qDebug() << doc;
    emit obsWriteToServer(doc);
}

void Observation::updateModel()
{
    employees->clear();
    employees->insertColumns(0, 8);
    employees->setHeaderData(1, Qt::Horizontal, "ФИО");
    employees->setHeaderData(2, Qt::Horizontal, "Отдел");
    employees->setHeaderData(3, Qt::Horizontal, "Должность");
    employees->setHeaderData(4, Qt::Horizontal, "Дата");
    employees->setHeaderData(5, Qt::Horizontal, "Время");
    employees->setHeaderData(6, Qt::Horizontal, "Температура");
    employees->setHeaderData(7, Qt::Horizontal, "Допуск к работе");
    emit observerStart();
    ui->tableView->setModel(employees);
    ui->tableView->hideColumn(0);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    for (int col=2;col<7;col++)
        ui->tableView->horizontalHeader()->setSectionResizeMode(col, QHeaderView::ResizeToContents);
}


void Observation::getResult(QString fio)
{
    qDebug() << fio;
}


void Observation::on_pushButton_2_clicked()
{
    emit changeAccept();
}

void Observation::employeeArrived(QString employee_name, QString post, QString dep, double temp, int is_temp_norm, QString photo_link, QPixmap p)
{
    if (employee_name=="<unk>")
    {
        ui->label_3->setText("Личность не установлена");
        ui->label_4->setText("Нет");
        ui->label_5->setText("Нет");
        ui->label_2->setText("Нет фото");
    }
    else
    {
        ui->label_3->setText(employee_name);
        ui->label_4->setText(dep);
        ui->label_5->setText(post);
        QPixmap syst_p(photo_link);
        ui->label_2->setPixmap(syst_p.scaled(ui->label_2->width(), ui->label_2->height()));
    }
    ui->label->setPixmap(p.scaled(ui->label->width(), ui->label->height()));
    QImage ing = p.toImage();
    qDebug()<<ing;
    if (is_temp_norm == HighTemp)
        ui->label_6->setText(QString::number(temp)+" *C (повышенная!)");
    else if (is_temp_norm == LowTemp)
        ui->label_6->setText("Ошибка измерения!");
    else
        ui->label_6->setText(QString::number(temp)+" *C");

    updateModel();
}

void Observation::idEndingObserver()
{
    QJsonObject obj;
    QJsonObject obj1;
    obj1.insert("id_user", m_id_user);
    obj.insert("main", obj1);
    obj.insert("type", CloseUser);
    QJsonDocument doc;
    doc.setObject(obj);
    emit obsWriteToServer(doc);
}
