#include "gamecontroller.h"
GameController::GameController(QGraphicsScene* s,QObject* parent):QObject(parent),scene(s){
 store.load();
 if(store.wasCorrupted()){
  bool ok=store.save();
  QTimer::singleShot(0,this,[ok]{QMessageBox::warning(nullptr,"FlyBird",ok?"存档损坏，已恢复默认值。":"存档损坏，默认值无法写入。");});
 }
 sound.setEffectVolumePercent(effectVolume());sound.setMusicVolumePercent(musicVolume());
 clock.start();buildScene();setState(State::Ready);
 connect(&counter,&ScoreCounter::scoreChanged,this,[this](int n){points->setPlainText(QString("得分 %1").arg(n));});
 timer.setTimerType(Qt::PreciseTimer);
 connect(&timer,&QTimer::timeout,this,&GameController::tick);timer.start(16);
 sound.startBackgroundMusic();
}
QGraphicsTextItem* GameController::layer(int z,int y,int h){
 auto panel=scene->addRect(0,0,352,h,QPen(Qt::NoPen),QColor(10,42,58,232));
 panel->setPos(24,y);panel->setZValue(z);
 auto t=new QGraphicsTextItem(panel);t->setTextWidth(336);t->setPos(8,8);
 t->setDefaultTextColor(Qt::white);t->setFont(QFont("Microsoft YaHei",11));return t;
}
void GameController::buildScene(){
 scene->addPixmap(QPixmap(":/assets/background-day.png").scaled(400,600))->setZValue(-100);
 scene->addRect(0,470,400,130,QPen(Qt::NoPen),QColor("#124158"))->setZValue(20);
 scene->addRect(0,470,400,6,QPen(Qt::NoPen),QColor("#ffca69"))->setZValue(21);
 auto hint=scene->addText("空格 / 左键   拍翅       P   暂停 / 继续\nH   最高分       S   设置       Esc   退出",QFont("Microsoft YaHei",11));
 hint->setDefaultTextColor(Qt::white);hint->setPos(48,501);hint->setZValue(22);
 scene->addItem(bird);
 points=scene->addText("得分 0",QFont("Microsoft YaHei",16,QFont::Bold));points->setPos(12,10);points->setZValue(50);
 ready=layer(100,70,158);ended=layer(110,109,248);paused=layer(130,162,110);records=layer(140,18,438);
 paused->setHtml("<center><h2>已暂停</h2>按 P 继续</center>");
}
void GameController::setState(State s){
 current=s;last=clock.nsecsElapsed();
 ready->parentItem()->setVisible(!history&&s==State::Ready);
 paused->parentItem()->setVisible(!history&&s==State::Paused);
 ended->parentItem()->setVisible(!history&&s==State::GameOver);
 records->parentItem()->setVisible(history);
 points->setVisible(!history&&(s==State::Running||s==State::Paused));
 ready->setHtml(QString("<center><h1 style='color:#ffd077'>FlyBird</h1>最高分　%1<br><br>空格或左键开始飞行</center>").arg(highScore()));
 sound.setBackgroundMusicPaused(history||s==State::Paused);
}
bool GameController::applySettings(int d,int fx,int music){
 store.setDifficulty(d);store.setVolume(fx);store.setMusicVolume(music);
 sound.setEffectVolumePercent(effectVolume());sound.setMusicVolumePercent(musicVolume());return store.save();
}
void GameController::toggleHighScoreView(){
 if(history){history=false;setState(previous);return;}
 previous=current;history=true;
 QString html=QString("<center><h2>最高分　%1</h2>记录版本 %2　·　最近十局<hr>").arg(highScore()).arg(store.recordVersion().toHtmlEscaped());
 for(auto r:store.records())html+=QString("%1　　 %2 分<br>").arg(r.time.toString("yyyy-MM-dd HH:mm")).arg(r.score);
 if(store.records().isEmpty())html+="暂无记录";
 records->setHtml(html+"<hr>按 H 返回</center>");setState(current==State::Running?State::Paused:current);
}
void GameController::togglePause(){
 if(history)return;
 if(current==State::Running)setState(State::Paused);
 else if(current==State::Paused)setState(State::Running);
}
void GameController::startRun(){
 qDeleteAll(obstacles);obstacles.clear();counter.resetRun();bird->reset();spawnObstacle();setState(State::Running);
}
void GameController::flapOrStart(){
 if(history||current==State::Paused)return;
 if(current!=State::Running)startRun();
 bird->flap();sound.playFlap();
}
void GameController::tick(){
 auto now=clock.nsecsElapsed();auto dt=qMin(0.05,(now-last)/1e9);last=now;
 if(current!=State::Running)return;
 advanceWorld(dt);checkCollision();if(current==State::Running)checkScore();
}
void GameController::spawnObstacle(){
 auto p=Config::difficultyProfile(difficulty());
 auto obj=new Pipe(qMin(p.baseSpeed+score()*4,p.maxSpeed),p.gap,p.width);
 scene->addItem(obj);obstacles.append(obj);
}
void GameController::advanceWorld(qreal dt){
 bird->step(dt);for(auto o:obstacles)o->moveStep(dt);
 while(!obstacles.isEmpty()&&obstacles.first()->isOffScreen())delete obstacles.takeFirst();
 if(obstacles.isEmpty()||obstacles.last()->x()<=180)spawnObstacle();
}
void GameController::checkScore(){
 for(auto o:obstacles)if(!o->isPassed()&&bird->x()>o->rightEdge()){
  o->markPassed();if(score()<999){counter.addPoint();sound.playScore();}
 }
}
void GameController::checkCollision(){
 for(auto o:obstacles)if(bird->collidesWithItem(o)){finishRun(FailReason::PipeHit);return;}
 auto r=bird->sceneBoundingRect();
 if(r.top()<=0)finishRun(FailReason::Top);
 else if(r.bottom()>=470)finishRun(FailReason::Ground);
}
void GameController::finishRun(FailReason reason){
 if(current!=State::Running)return;
 counter.commitHighScore();store.addRecord(score());bool ok=store.save();sound.playHit();
 auto why=reason==FailReason::Top?"触及上边界":reason==FailReason::Ground?"触地":"撞到管道";
 ended->setHtml(QString("<center><img src=':/assets/gameover.png' width='160'><br>游戏结束 · %1<br>本次得分：%2　最高分：%3<br><br>空格或左键重新开始<br>S 设置　 H 最高分　 Esc 退出<br>%4</center>").arg(why).arg(score()).arg(highScore()).arg(ok?"":"存档写入失败"));
 setState(State::GameOver);
}

