#include "dbconnector.h"

QString DBConnector::dbHost;
QString DBConnector::dbName;
QString DBConnector::dbUser;
QString DBConnector::dbPass;

DBConnector::DBConnector()
{
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(dbHost);
    db.setDatabaseName(dbName);
    db.setUserName(dbUser);
    db.setPassword(dbPass);
    if (db.open())
    {
        qDebug() << "Connected to database";
    }
    else
    {
        qDebug()  << "Didn't connect to database";
    }

    detectorYN = cv::FaceDetectorYN::create("d://Projects/models/face_detection_yunet_2022mar.onnx", "", cv::Size(320, 320), 0.9, 0.3, 5000);
    recognizerSF = cv::FaceRecognizerSF::create("d://Projects/models/face_recognition_sface_2021dec.onnx", "");

    QSqlQuery query(db);
    query.exec("insert into dates(date) values ('"+QDate::currentDate().toString("dd.MM.yyyy")+"') ON CONFLICT DO NOTHING;");
}

DBConnector* DBConnector::getInstance()
{
    static DBConnector instance;
    return &instance;
}

void DBConnector::setBuff(QByteArray byte_in)
{
     QSqlQuery query(db);

     QJsonDocument str = QJsonDocument::fromJson(byte_in);
     int type = str.object().value("type").toInt();
     QJsonObject receivedObj = str.object().value("main").toObject();
     qDebug() << "Received " << str;

     switch (type)
     {
     case Authorize:
     {
         QString login = receivedObj.value("login").toString();
         QString password = receivedObj.value("pass").toString();
         query.exec("select id_user, id_type from users where login = '"+login+"' and password= '"+password+"';");

        if(query.first())
        {
             int post = query.value(query.record().indexOf("id_type")).toInt();
             int id_user = query.value(query.record().indexOf("id_user")).toInt();
             query.exec("select id_date from dates where date='"+QDate::currentDate().toString("dd.MM.yyyy")+"';");
             query.first();
             int id_date = query.value(query.record().indexOf("id_date")).toInt();
             query.exec("insert into sessions(id_date, id_user, time_start, time_end) values "
                        "("+QString::number(id_date)+","+QString::number(id_user)+",'"+QTime::currentTime().toString("hh:mm:ss")+"',"
                        " '"+QString::number(0)+"');");
             QJsonObject obj;
             obj.insert("type", Authorize);
             QJsonObject obj1;
             obj1.insert("userType", post);
             obj1.insert("id_user", id_user);
             obj.insert("main",obj1);
             QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
             break;
        }
        QJsonObject obj;
        obj.insert("type", Authorize);
        QJsonObject obj1;
        obj1.insert("userType", -1);
        obj1.insert("id_user", -1);
        obj1.insert("name", "");
        obj.insert("main", obj1);
        QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
        break;
     }
     case StartAdmin:
     {
         QJsonObject obj;
         obj.insert("type", StartAdmin);
         QJsonArray arr;
         query.exec("select id_employee, employee_name, photo_link, post, department, login, password, type from employees left join (users join types using(id_type)) using(id_employee) "
                    "where employee_name!='<unk>' order by employee_name;");
         while (query.next())
        {
            int id_employee = query.value(query.record().indexOf("id_employee")).toInt();
            QString employee_name = query.value(query.record().indexOf("employee_name")).toString();
            QString post = query.value(query.record().indexOf("post")).toString();
            QString department = query.value(query.record().indexOf("department")).toString();
            QString login = query.value(query.record().indexOf("login")).toString();
            QString password=query.value(query.record().indexOf("password")).toString();
            QString photo_link=query.value(query.record().indexOf("photo_link")).toString();
            QString status = query.value(query.record().indexOf("type")).toString();

            QJsonObject obj1;
            obj1.insert("id_employee", id_employee);
            obj1.insert("employee_name", employee_name);
            obj1.insert("post", post);
            obj1.insert("department", department);
            obj1.insert("login", login);
            obj1.insert("password",password);
            obj1.insert("status",status);
            obj1.insert("photo_link", photo_link);
            arr.append(obj1);
        }
            QJsonObject mainObj;
            mainObj.insert("data", arr);
            obj.insert("main", mainObj);
            QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
        break;
     }
     case AddEmpStart:
     {
         QJsonObject obj;
         obj.insert("type", AddEmpStart);
         QJsonArray arr;
         query.exec("select type from types;");
         while (query.next())
         {
             QString status = query.value(query.record().indexOf("type")).toString();
             QJsonObject obj1;
             obj1.insert("status", status);
             arr.append(obj1);
         }
         QJsonObject mainObj;
         mainObj.insert("data", arr);
         obj.insert("main", mainObj);
         QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
     break;
     }
     case EditEmpStart:
     {
         QJsonObject obj;
         obj.insert("type", EditEmpStart);
         QJsonArray arr;
         query.exec("select type from types;");
         while (query.next())
         {
             QString status = query.value(query.record().indexOf("type")).toString();
             QJsonObject obj1;
             obj1.insert("status", status);
             arr.append(obj1);
         }
         QJsonObject mainObj;
         mainObj.insert("data", arr);
         obj.insert("main", mainObj);
         QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
     break;
     }
     case AddEmployee:
     {
         QJsonObject obj;
         obj.insert("type", AddEmployee);
         QString link = receivedObj.value("photo_link").toString();
         qDebug()<<link;
         link[0] = link[0].toLower();
         link.replace(":\\\\","://");
         link.replace("\\","/");
         qDebug()<<link;
         //std::string photo = link.toStdString();
         int id_employee = receivedObj.value("id_employee").toInt();
         QString login = receivedObj.value("login").toString();
         QString pass = receivedObj.value("pass").toString();
         QString employee_name = receivedObj.value("employee_name").toString();
         QString post = receivedObj.value("post").toString();
         QString dep = receivedObj.value("dep").toString();
         QString status = receivedObj.value("status").toString();

         cv::Mat input_data = cv::imread(link.toStdString());
         int imageWidth = int(input_data.cols * 0.25);
         int imageHeight = int(input_data.rows * 0.25);
         cv::resize(input_data, input_data, cv::Size(imageWidth, imageHeight));

         detectorYN->setInputSize(input_data.size());
         cv::Mat in_face;
         detectorYN->detect(input_data, in_face);

         cv::Mat cropped_face;
         recognizerSF->alignCrop(input_data, in_face.row(0), cropped_face);

         cv::Mat in_feature;
         recognizerSF->feature(cropped_face, in_feature);
         in_feature = in_feature.clone();

         QString arrString = "'{";
         for (unsigned int i=0; i<in_feature.cols;i++)
         {
             arrString += QString::number(in_feature.at<float>(0,i));
             if (i < in_feature.cols-1)
                 arrString += ",";
         }
         arrString += "}'";

         if (status!="Нет статуса")
         {
              query.exec("select login from users where login = '"+login+"';");
              if (query.first())
              {
                  QJsonObject mainObj;
                  mainObj.insert("id_employee", -1);
                  obj.insert("main", mainObj);
                  QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
                  break;
              }
              else
              {
                  query.exec("insert into employees(employee_name, post, department, photo_link, face) values('"+employee_name+"','"+post+"','"+dep+"','"+link+"',"+arrString+")");
                  query.exec("select max(id_employee) from employees");
                  query.first();
                  int new_id = query.value(query.record().indexOf("max")).toInt();
                  query.exec("select id_type from types where type='"+status+"';");
                  query.first();
                  int id_type = query.value(query.record().indexOf("id_type")).toInt();
                  query.exec("insert into users(login, password, id_employee, id_type) values('"+login+"','"+pass+"',"+QString::number(new_id)+","+QString::number(id_type)+");");
                  qDebug()<<"\n\n\nd\n\n\n";
                  QJsonObject mainObj;
                  mainObj.insert("id_employee", 1);
                  obj.insert("main", mainObj);
                  QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
                  break;
              }

         }
         else
         {
             query.exec("insert into employees(employee_name, post, department, photo_link, face) values('"+employee_name+"','"+post+"','"+dep+"','"+link+"',"+arrString+");");
             QJsonObject mainObj;
             mainObj.insert("id_employee", 1);
             obj.insert("main", mainObj);
             QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
             break;
         }
     }
     case EditEmployee:
     {
         QJsonObject obj;
         obj.insert("type", EditEmployee);
         QString link = receivedObj.value("photo_link").toString();
         qDebug()<<link;
         //std::string photo = link.toStdString();
         int id_employee = receivedObj.value("id_employee").toInt();
         QString login = receivedObj.value("login").toString();
         QString pass = receivedObj.value("pass").toString();
         QString employee_name = receivedObj.value("employee_name").toString();
         QString post = receivedObj.value("post").toString();
         QString dep = receivedObj.value("dep").toString();
         QString status = receivedObj.value("status").toString();

         if (status!="Нет статуса")
         {
              query.exec("select login from users where login = '"+login+"' and id_employee != "+QString::number(id_employee)+";");
              if (query.first())
              {
                  QJsonObject mainObj;
                  mainObj.insert("id_employee", -1);
                  obj.insert("main", mainObj);
                  QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
                  break;
              }
              else
              {
                  query.exec("update employees set employee_name='"+employee_name+"', post='"+post+"', department='"+dep+"' where id_employee="+QString::number(id_employee)+";");
                  query.exec("select id_type from types where type='"+status+"';");
                  query.first();
                  int id_type = query.value(query.record().indexOf("id_type")).toInt();
                  query.exec("delete from users where id_employee="+QString::number(id_employee)+";");
                  query.exec("insert into users(login, password, id_employee, id_type) values('"+login+"','"+pass+"',"+QString::number(id_employee)+","+QString::number(id_type)+");");
                  QJsonObject mainObj;
                  mainObj.insert("id_employee", 1);
                  obj.insert("main", mainObj);
                  QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
                  break;
              }

         }
         else
         {
             query.exec("update employees set employee_name='"+employee_name+"', post='"+post+"', department='"+dep+"' where id_employee="+QString::number(id_employee)+";");
             query.exec("delete from users where id_employee="+QString::number(id_employee)+";");
             QJsonObject mainObj;
             mainObj.insert("id_employee", 1);
             obj.insert("main", mainObj);
             QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
             break;
         }
     }
     case DeleteEmployee:
     {
         int id_employee = receivedObj.value("id_emp").toInt();
         query.exec("delete from employees where id_employee="+QString::number(id_employee)+";");

         QJsonObject obj;
         obj.insert("type", DeleteEmployee);
         QJsonObject mainObj;
         mainObj.insert("id_employee", id_employee);
         obj.insert("main", mainObj);
         QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
         break;
     }
     case StartObserver:
     {
         QJsonObject obj;
         obj.insert("type", StartObserver);
         QJsonArray arr;
         query.exec("select id_journal, employee_name, post, department, date, time, dopusk, temp from "
         "((dates join (journal join employees using(id_employee)) using(id_date)) join dopusks using (id_dopusk)) join temps using(id_temp) order by id_date desc, time desc;");
         while (query.next())
        {
            int id_journal = query.value(query.record().indexOf("id_journal")).toInt();
            QString employee_name = query.value(query.record().indexOf("employee_name")).toString();
            QString post = query.value(query.record().indexOf("post")).toString();
            QString department = query.value(query.record().indexOf("department")).toString();
            QString date = query.value(query.record().indexOf("date")).toString();
            QString time=query.value(query.record().indexOf("time")).toString();
            QString dopusk=query.value(query.record().indexOf("dopusk")).toString();
            double temp = query.value(query.record().indexOf("temp")).toDouble();

            QJsonObject obj1;
            obj1.insert("id_journal", id_journal);
            obj1.insert("employee_name", employee_name);
            obj1.insert("post", post);
            obj1.insert("department", department);
            obj1.insert("date", date);
            obj1.insert("time",time);
            obj1.insert("dopusk",dopusk);
            obj1.insert("temp",temp);

            arr.append(obj1);
        }
            QJsonObject mainObj;
            mainObj.insert("data", arr);
            obj.insert("main", mainObj);
            QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
         break;
     }
     case ChangeAccept:
     {
         int id_journal = receivedObj.value("id_journal").toInt();
         query.exec("update journal set id_dopusk=(select id_dopusk from dopusks where dopusk='accept_by_security') "
                    " where id_journal="+QString::number(id_journal)+";");

         QJsonObject obj;
         obj.insert("type", ChangeAccept);
         QJsonObject mainObj;
         mainObj.insert("id_journal", id_journal);
         obj.insert("main", mainObj);
         QMetaObject::invokeMethod(sender(), "resultQuery", Qt::QueuedConnection, Q_ARG(QJsonObject, obj));
         break;
     }
     case TypeForDevice:
     {
         photoReceive = true;
         objForPhoto.insert("temp", round(receivedObj.value("temp").toDouble()*10)/10);
         break;
     }
     case CloseUser:
     {
         int id_user = receivedObj.value("id_user").toInt();
         query.exec("select id_date from dates where date='"+QDate::currentDate().toString("dd.MM.yyyy")+"';");
         query.first();
         int id_date = query.value(query.record().indexOf("id_date")).toInt();
         qDebug()<<id_date;
         query.exec("update sessions set time_end='"+QTime::currentTime().toString("hh:mm:ss")+"' where id_user = "+QString::number(id_user)+""
                    " and id_date = "+QString::number(id_date)+";");
         break;
     }
     default:
     {
         if (photoReceive)
         {
                 array.append(byte_in);
                 QJsonObject obj;
                 qDebug() << "part" << photoReceive;

                 map.loadFromData(array,"JPEG");
                 image = map.toImage();
                 qDebug()<<image;

                 if  (!(image.pixel(image.width()-1,image.height()-1)  ==  4286611584))
                 {
                     QString employee_name = "<unk>";
                     QString post = "<unk>";
                     QString department = "<unk>";
                     query.exec("select id_employee from employees where employee_name='<unk>';");
                     query.first();
                     int id = query.value(query.record().indexOf("id_employee")).toInt();
                     std::string photo_link = "<unk>";
                     QString dopusk = "decline";
                     int flag = 0;

                     qDebug()<<(image.pixel(image.width()-1,image.height()-1) ==  4286611584);
                     array.clear();
                     photoReceive=false;

                     double temp = objForPhoto.value("temp").toDouble();

                     query.exec("select min(temp), max(temp) from temps where temp != 0 and temp<=34");
                     query.first();
                     double max_t = query.value(query.record().indexOf("max")).toDouble();
                     double min_t = query.value(query.record().indexOf("min")).toDouble();

                     Temp is_temp_norm;

                     if (temp > max_t)
                         is_temp_norm = HighTemp;
                     else if (temp < min_t)
                     {
                         is_temp_norm = LowTemp;
                         temp = 0.0;
                     }
                     else
                         is_temp_norm = NormTemp;

                     objForPhoto.insert("is_temp_norm", is_temp_norm);

                     cv::Mat new_input = iToM(image);

                     detectorYN->setInputSize(new_input.size());
                     cv::Mat face;
                     detectorYN->detect(new_input, face);

                     QBuffer b;
                     b.open(QIODevice::WriteOnly);
                     map.save(&b, "JPEG");
                     auto const encoded = b.data().toBase64();
                     auto val = QLatin1String(encoded);

                     if (face.rows < 1)
                     {
                         qDebug() << "cannot find face";
                         int id_employee = id;
                         query.exec("select id_date from dates where date='"+QDate::currentDate().toString("dd.MM.yyyy")+"';");
                         query.first();
                         int id_date = query.value(query.record().indexOf("id_date")).toInt();
                         query.exec("select id_temp from temps where temp="+QString::number(temp)+";");
                         query.first();
                         int id_temp = query.value(query.record().indexOf("id_temp")).toInt();
                         query.exec("select id_dopusk from dopusks where dopusk='"+dopusk+"';");
                         query.first();
                         int id_dopusk = query.value(query.record().indexOf("id_dopusk")).toInt();
                         query.exec("insert into journal (id_employee, id_date, id_temp, id_dopusk, time) "
                         "values ("+QString::number(id_employee)+","+QString::number(id_date)+","+QString::number(id_temp)+","+QString::number(id_dopusk)+",'"+QTime::currentTime().toString("hh:mm:ss")+"');");
                         obj.insert("type", ReceiveTemp);
                         objForPhoto.insert("employee_name", employee_name);
                         objForPhoto.insert("post", post);
                         objForPhoto.insert("department", department);
                         objForPhoto.insert("photo_link", QString::fromStdString(photo_link));
                         objForPhoto.insert("photo", val);
                         obj.insert("main", objForPhoto);
                         QJsonDocument doc;
                         doc.setObject(obj);
                         QMetaObject::invokeMethod(sender(), "resultForDevice", Qt::QueuedConnection, Q_ARG(int, flag));
                         emit dataForAll(doc);
                         objForPhoto.empty();
                         break;
                     }

                     cv::Mat cropped_face;
                     recognizerSF->alignCrop(new_input, face.row(0), cropped_face);

                     cv::Mat new_feature;
                     recognizerSF->feature(cropped_face, new_feature);
                     new_feature = new_feature.clone();

                     double max_cos_sim = 0.3;

                     query.exec("select min(id_employee), max(id_employee) from employees");
                     query.first();
                     int max_id = query.value(query.record().indexOf("max")).toInt();
                     int min_id = query.value(query.record().indexOf("min")).toInt();
                     for(int i=min_id; i<=max_id;i++)
                     {
                         query.exec("select face, employee_name, post, department, photo_link from employees where id_employee="+QString::number(i)+";");
                         if (query.first())
                         {
                             QString db_feature = query.value(query.record().indexOf("face")).toString();
                             if (!db_feature.isNull())
                             {db_feature = db_feature.mid(1, db_feature.size()-2);
                             std::vector<QString> f = db_feature.split(',').toVector().toStdVector();
                             std::vector<float> mat;
                             for(int z=0;z<(int)f.size();z++)
                             {
                                 mat.push_back(f[z].toFloat());
                             }
                             cv::Mat feature_to_compare = cv::Mat(mat).t();

                             double cos_sim = recognizerSF->match(new_feature, feature_to_compare, cv::FaceRecognizerSF::DisType::FR_COSINE);
                             qDebug() << cos_sim;
                             if (cos_sim >= max_cos_sim)
                                 {
                                     max_cos_sim = cos_sim;
                                     employee_name = query.value(query.record().indexOf("employee_name")).toString();
                                     post = query.value(query.record().indexOf("post")).toString();
                                     department = query.value(query.record().indexOf("department")).toString();
                                     photo_link = query.value(query.record().indexOf("photo_link")).toString().toStdString();
                                     id = i;
                                 }
                             }}
                             }

                     if (employee_name!="<unk>" && is_temp_norm == NormTemp)
                     {
                         dopusk = "accept";
                         flag = 1;
                     }

                     int id_employee = id;
                     query.exec("select id_date from dates where date='"+QDate::currentDate().toString("dd.MM.yyyy")+"';");
                     query.first();
                     int id_date = query.value(query.record().indexOf("id_date")).toInt();
                     query.exec("select id_temp from temps where temp="+QString::number(temp)+";");
                     query.first();
                     int id_temp = query.value(query.record().indexOf("id_temp")).toInt();
                     query.exec("select id_dopusk from dopusks where dopusk='"+dopusk+"';");
                     query.first();
                     int id_dopusk = query.value(query.record().indexOf("id_dopusk")).toInt();
                     query.exec("insert into journal (id_employee, id_date, id_temp, id_dopusk, time) "
                     "values ("+QString::number(id_employee)+","+QString::number(id_date)+","+QString::number(id_temp)+","+QString::number(id_dopusk)+",'"+QTime::currentTime().toString("hh:mm:ss")+"');");
                     obj.insert("type", ReceiveTemp);
                     objForPhoto.insert("employee_name", employee_name);
                     objForPhoto.insert("post", post);
                     objForPhoto.insert("department", department);
                     objForPhoto.insert("photo_link", QString::fromStdString(photo_link));
                     objForPhoto.insert("photo", val);
                     obj.insert("main", objForPhoto);
                     QJsonDocument doc;
                     QMetaObject::invokeMethod(sender(), "resultForDevice", Qt::QueuedConnection, Q_ARG(int, flag));
                     doc.setObject(obj);
                     emit dataForAll(doc);
                     objForPhoto.empty();
                 }
         }
         else array.clear();
         break;
     }
 }
}

cv::Mat DBConnector::iToM(QImage &input, bool cloneInputData)
{
    switch ( input.format() )
    {
    case QImage::Format_ARGB32:
    case QImage::Format_ARGB32_Premultiplied:
    {
        cv::Mat  matrix( input.height(), input.width(), CV_8UC4, const_cast<uchar*>(input.bits()), static_cast<size_t>(input.bytesPerLine()));
        return (cloneInputData ? matrix.clone() : matrix);
    }

    case QImage::Format_RGB32:
    case QImage::Format_RGB888:
    {
        QImage   swap_img = input;
        if ( input.format() == QImage::Format_RGB32 )
        {
            swap_img = swap_img.convertToFormat( QImage::Format_RGB888 );
        }
        swap_img = swap_img.rgbSwapped();
        return cv::Mat(swap_img.height(), swap_img.width(),CV_8UC3, const_cast<uchar*>(swap_img.bits()), static_cast<size_t>(swap_img.bytesPerLine())).clone();
    }
    case QImage::Format_Indexed8:
    {
        cv::Mat  mat(input.height(), input.width(), CV_8UC1, const_cast<uchar*>(input.bits()),static_cast<size_t>(input.bytesPerLine()));
        return (cloneInputData ? mat.clone() : mat);
    }

    default:
        break;
    }
    return cv::Mat();
}
