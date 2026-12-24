#include "gameview.h"
#include <QtTest>
class TestBird:public QObject{
 Q_OBJECT
private slots:
 void gravity(){Bird b;b.step(.1);QCOMPARE(b.y(),268.);}
 void flap(){Bird b;b.flap();QCOMPARE(b.velocity(),-520.);b.step(.01);QVERIFY(b.y()<250);}
 void terminal(){Bird b;b.step(1);QCOMPARE(b.velocity(),760.);}
 void reset(){Bird b;b.flap();b.step(.1);b.reset();QCOMPARE(b.pos(),QPointF(100,250));QCOMPARE(b.velocity(),0.);QVERIFY(!b.pixmap().isNull());}
 void invalid(){Bird b;b.step(-1);b.step(0);QCOMPARE(b.y(),250.);}
};
class TestPipe:public QObject{
 Q_OBJECT
private slots:
 void gap(){Pipe p(150,160,52);QVERIFY(!p.shape().contains(QPointF(10,p.gapTop()+1)));QVERIFY(p.shape().contains(QPointF(10,p.gapTop()-1)));}
 void bounds(){for(int i=0;i<200;i++){Pipe p(150,160,52);QVERIFY(p.gapTop()>=70&&p.gapTop()<=240);}}
 void move(){Pipe p(150,160,52);p.moveStep(.2);QCOMPARE(p.x(),410.);}
 void passed(){Pipe p(150,160,52);QVERIFY(!p.isPassed());p.markPassed();QVERIFY(p.isPassed());}
 void offscreen(){Pipe p(150,160,52);p.setX(-62);QVERIFY(!p.isOffScreen());p.setX(-63);QVERIFY(p.isOffScreen());}
 void levels(){auto a=Config::difficultyProfile(0),b=Config::difficultyProfile(1),c=Config::difficultyProfile(2);QVERIFY(a.gap>b.gap&&b.gap>c.gap&&a.width<b.width&&b.width<c.width&&a.baseSpeed<b.baseSpeed&&b.baseSpeed<c.baseSpeed);}
};
class TestScoreCounter:public QObject{
 Q_OBJECT
 QTemporaryDir dir{QDir::currentPath()+"/unit-XXXXXX"};
private slots:
 void points(){SaveManager s;ScoreCounter c(&s);QSignalSpy spy(&c,&ScoreCounter::scoreChanged);c.addPoint();QCOMPARE(spy.count(),1);QCOMPARE(c.score(),1);}
 void reset(){SaveManager s;ScoreCounter c(&s);c.addPoint();c.commitHighScore();c.resetRun();QCOMPARE(c.score(),0);QCOMPARE(c.highScore(),1);}
 void persistence(){SaveManager s(dir.filePath("s"));ScoreCounter c(&s);c.addPoint();c.commitHighScore();QVERIFY(s.save());SaveManager t(dir.filePath("s"));QVERIFY(t.load());QCOMPARE(t.highScore(),1);}
 void lower(){SaveManager s;s.setHighScore(5);ScoreCounter c(&s);c.addPoint();c.commitHighScore();QCOMPARE(c.highScore(),5);}
 void limit(){SaveManager s;ScoreCounter c(&s);for(int i=0;i<1001;i++)c.addPoint();QCOMPARE(c.score(),999);}
};
class TestSaveManager:public QObject{
 Q_OBJECT
 QTemporaryDir dir{QDir::currentPath()+"/unit-XXXXXX"};
 QString path=dir.filePath("save.dat");
 void write(QJsonObject j){QFile f(path);QVERIFY(f.open(QIODevice::WriteOnly));f.write(QJsonDocument(j).toJson());}
 QJsonObject read(){QFile f(path);f.open(QIODevice::ReadOnly);return QJsonDocument::fromJson(f.readAll()).object();}
private slots:
 void defaults(){SaveManager s(dir.filePath("absent"));QVERIFY(s.load());QCOMPARE(s.highScore(),0);QCOMPARE(s.difficulty(),1);}
 void roundtrip(){SaveManager s(path);s.setVolume(7);s.setMusicVolume(88);s.setDifficulty(2);s.addRecord(6);QVERIFY(s.save());QVERIFY(s.load());QCOMPARE(s.volume(),7);QCOMPARE(s.musicVolume(),88);QCOMPARE(s.difficulty(),2);QCOMPARE(s.records().first().score,6);}
 void latest(){SaveManager s(path);for(int i=0;i<12;i++)s.addRecord(i);QVERIFY(s.save()&&s.load());QCOMPARE(s.records().size(),10);QCOMPARE(s.records().last().score,2);QCOMPARE(s.records().first().score,11);}
 void corrupt(){write({});SaveManager s(path);QVERIFY(!s.load()&&s.wasCorrupted());QCOMPARE(s.highScore(),0);}
 void range(){SaveManager s(path);QVERIFY(s.save());auto j=read();j["highScore"]=1000;write(j);QVERIFY(!s.load()&&s.wasCorrupted());}
 void legacy(){SaveManager s(path);s.setVolume(18);QVERIFY(s.save());auto j=read();j.remove("musicVolume");write(j);QVERIFY(s.load());QCOMPARE(s.musicVolume(),18);}
};
class TestGame:public QObject{
 Q_OBJECT
 using State=GameController::State;
private slots:
 void inputs(){
 GameView v;v.show();auto c=v.c;QCOMPARE(c->state(),State::Ready);
 QTest::mouseClick(v.viewport(),Qt::RightButton);QCOMPARE(c->state(),State::Ready);
 QTest::keyClick(&v,Qt::Key_Space);QCOMPARE(c->state(),State::Running);
 QTest::keyClick(&v,Qt::Key_H);QCOMPARE(c->state(),State::Paused);
 QTest::keyClick(&v,Qt::Key_P);QCOMPARE(c->state(),State::Paused);
 QTest::keyClick(&v,Qt::Key_H);QCOMPARE(c->state(),State::Running);
 QTest::keyClick(&v,Qt::Key_P);auto pos=c->bird->pos();QTest::qWait(80);QCOMPARE(c->bird->pos(),pos);
 QTest::keyClick(&v,Qt::Key_P);QTRY_COMPARE_WITH_TIMEOUT(c->state(),State::GameOver,3000);
 QTest::mouseClick(v.viewport(),Qt::LeftButton);QCOMPARE(c->state(),State::Running);
 QTest::keyClick(&v,Qt::Key_Escape);QVERIFY(!v.isVisible());
 }
 void collision(){
 GameView v;auto c=v.c;c->flapOrStart();auto p=c->obstacles.first();p->setX(100);c->bird->setY(12);c->checkCollision();QCOMPARE(c->state(),State::GameOver);
 c->flapOrStart();c->bird->setY(0);c->checkCollision();QCOMPARE(c->state(),State::GameOver);
 c->flapOrStart();c->obstacles.first()->setX(0);c->checkScore();c->checkScore();QCOMPARE(c->score(),1);
 }
 void settings(){
 qInfo()<<"start settings"; GameView v;v.show();qInfo()<<"shown";QTimer timer;QObject::connect(&timer,&QTimer::timeout,[]{qInfo()<<"timer";for(auto w:QApplication::topLevelWidgets())if(auto d=qobject_cast<QDialog*>(w);d && d->isVisible()){if(auto b=d->findChild<QComboBox*>())b->setCurrentIndex(2);qInfo()<<"accept";d->accept();}});timer.start(100);
 QTest::keyClick(&v,Qt::Key_S);QCOMPARE(v.c->difficulty(),2);
 qInfo()<<"reading";SaveManager other;QVERIFY(other.load());QCOMPARE(other.difficulty(),2);qInfo()<<"read";
 }
 void writeFailure(){QTemporaryDir d;SaveManager s(d.path());QVERIFY(!s.save());}
};
int main(int argc,char**argv){
 QApplication app(argc,argv);QStandardPaths::setTestModeEnabled(true);
 app.setApplicationName("FlyBirdTest-"+QUuid::createUuid().toString(QUuid::Id128));
 TestBird b;TestPipe p;TestScoreCounter c;TestSaveManager s;TestGame g;
 int result=0;for(QObject* t:QList<QObject*>{&b,&p,&c,&s,&g})result|=QTest::qExec(t);
 return result;
}
#include "tst_flybird.moc"



