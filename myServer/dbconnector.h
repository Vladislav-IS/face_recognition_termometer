#ifndef DBCONNECTOR_H
#define DBCONNECTOR_H

#include <QObject>
#include <QtSql>
#include <QThreadPool>
#include <QTime>
#include <QDate>
#include <QImage>
#include <QPixmap>
#include <opencv2/dnn/dnn.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect/face.hpp>
#include <opencv2/objdetect/objdetect.hpp>
#include <opencv2/imgcodecs/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/features2d.hpp>

class DBConnector : public QObject
{
    Q_OBJECT

    DBConnector();
    QSqlDatabase db;

    cv::Ptr<cv::FaceDetectorYN> detectorYN;
    cv::Ptr<cv::FaceRecognizerSF> recognizerSF;

    QJsonObject objForPhoto;
    bool photoReceive = false;
    QByteArray array;
    QPixmap map;
    QImage image;

public:
    static DBConnector* getInstance();
    static QString dbHost;
    static QString dbName;
    static QString dbUser;
    static QString dbPass;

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

    cv::Mat iToM(QImage &input, bool cloneInputData = true);

signals:
    void dataForAll(QJsonDocument);

public slots:
    void setBuff(QByteArray byte_in);
};

#endif // DBCONNECTOR_H
