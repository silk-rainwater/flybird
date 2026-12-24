#pragma once
#include "bird.h"
#include "pipe.h"
#include "scorecounter.h"
#include "soundmanager.h"
class GameController:public QObject{
 friend class TestGame;
public:
 enum class State{Ready,Running,Paused,GameOver};
 enum class FailReason{PipeHit,Top,Ground};
 GameController(QGraphicsScene*,QObject*);
 State state()const{return current;}
 int score()const{return counter.score();}
 int highScore()const{return counter.highScore();}
 int difficulty()const{return store.difficulty();}
 int effectVolume()const{return store.volume();}
 int musicVolume()const{return store.musicVolume();}
 bool applySettings(int,int,int);
 bool canConfigure()const{return !history&&(current==State::Ready||current==State::GameOver);}
 void flapOrStart();
 void togglePause();
 void toggleHighScoreView();
private:
 QGraphicsScene* scene;
 Bird* bird=new Bird;
 SaveManager store;
 ScoreCounter counter{&store};
 SoundManager sound;
 QTimer timer;QElapsedTimer clock;qint64 last=0;
 QList<Obstacle*> obstacles;
 State current=State::Ready,previous=State::Ready;
 bool history=false;
 QGraphicsTextItem *ready,*ended,*paused,*records,*points;
 QGraphicsTextItem* layer(int,int,int);
 void buildScene();
 void setState(State);
 void startRun();
 void tick();
 void advanceWorld(qreal);
 void spawnObstacle();
 void checkScore();
 void checkCollision();
 void finishRun(FailReason);
};
