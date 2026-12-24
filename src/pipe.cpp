#include "pipe.h"
Pipe::Pipe(qreal s,int g,int width):rate(s),gap(g),w(width){
 top=QRandomGenerator::global()->bounded(70,qMax(71,401-g));
 setX(440);
 QPixmap img(":/assets/pipe-green.png");
 auto upper=new QGraphicsPixmapItem(img.scaled(w,top),this);
 upper->setRotation(180);upper->setPos(w,top);
 auto lower=new QGraphicsPixmapItem(img.scaled(w,470-top-gap),this);
 lower->setY(top+gap);
}
QPainterPath Pipe::shape()const{
 QPainterPath p;p.addRect(0,0,w,top);p.addRect(0,top+gap,w,470-top-gap);return p;
}
