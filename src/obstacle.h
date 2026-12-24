#pragma once
#include "common.h"
class Obstacle:public QGraphicsItem{
public:
 virtual void moveStep(qreal)=0;
 virtual bool isPassed()const=0;
 virtual void markPassed()=0;
 virtual bool isOffScreen()const=0;
 virtual qreal rightEdge()const=0;
};
