#pragma once
#include "obstacle.h"
class Pipe:public Obstacle{
 qreal rate;int top,gap,w;bool passed=false;
public:
 Pipe(qreal speed,int gap,int width);
 QRectF boundingRect()const override{return {0,0,qreal(w),470};}
 void paint(QPainter*,const QStyleOptionGraphicsItem*,QWidget*)override{}
 QPainterPath shape()const override;
 void moveStep(qreal dt)override{setX(x()-rate*dt);}
 bool isPassed()const override{return passed;}
 void markPassed()override{passed=true;}
 bool isOffScreen()const override{return rightEdge()<-10;}
 qreal rightEdge()const override{return x()+w;}
 int gapTop()const{return top;}
 int gapHeight()const{return gap;}
 int width()const{return w;}
 qreal speed()const{return rate;}
};
