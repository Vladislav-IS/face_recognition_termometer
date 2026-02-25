#include "helper.h"
#include <QLabel>
#include <QVBoxLayout>

helper::helper(QWidget *parent) : QWidget(parent)
{
    y = new QLabel;
    y->setGeometry(0,0,640,480);
    QVBoxLayout* g = new QVBoxLayout;
    g->addWidget(y);
    setLayout(g);
}

void helper::setLabel(QPixmap p)
{
   y->setPixmap(p);
}


