#ifndef HELPER_H
#define HELPER_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>

class helper : public QWidget
{

    Q_OBJECT

QLabel* y;

public:
    explicit helper(QWidget *parent = nullptr);
    void setLabel(QPixmap);

signals:

};

#endif // HELPER_H
