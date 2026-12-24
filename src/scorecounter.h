#pragma once
#include "savemanager.h"
class ScoreCounter:public QObject{
 Q_OBJECT
 SaveManager* store;int n=0;
public:
 explicit ScoreCounter(SaveManager* s):store(s){}
 int score()const{return n;}
 int highScore()const{return store->highScore();}
 void resetRun(){n=0;emit scoreChanged(n);}
 void addPoint();
 void commitHighScore(){if(n>highScore())store->setHighScore(n);}
signals:
 void scoreChanged(int);
};
