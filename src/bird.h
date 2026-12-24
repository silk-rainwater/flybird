#pragma once
#include "common.h"
class Bird: public QGraphicsPixmapItem {
 qreal v=0;
 QPixmap up{":/assets/bluebird-upflap.png"},mid{":/assets/bluebird-midflap.png"},down{":/assets/bluebird-downflap.png"};
public:
 Bird(){setZValue(10);reset();}
 void reset(){v=0;setPos(100,250);setPixmap(mid);}
 void flap(){v=-520;setPixmap(up);}
 void step(qreal dt);
 qreal velocity()const{return v;}
};
