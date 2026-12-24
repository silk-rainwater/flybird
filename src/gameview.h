#pragma once
#include "gamecontroller.h"
class GameView:public QGraphicsView{
 friend class TestGame;
 GameController* c;
 void fitSceneToView(){fitInView(sceneRect(),Qt::KeepAspectRatio);}
 void openSettingsDialog();
 void resizeEvent(QResizeEvent* e)override{QGraphicsView::resizeEvent(e);fitSceneToView();}
 void keyPressEvent(QKeyEvent*)override;
 void mousePressEvent(QMouseEvent* e)override{if(e->button()==Qt::LeftButton)c->flapOrStart();}
public:
 GameView();
};
