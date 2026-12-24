#pragma once
#include "config.h"
struct GameRecord{int score;QDateTime time;};
class SaveManager {
 QString path,version=Config::Version;
 int best=0,level=1,fx=70,bgm=35;
 bool bad=false;
 QList<GameRecord> history;
public:
 explicit SaveManager(QString p=QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation)+"/save.dat"):path(p){}
 void resetToDefaults(){*this=SaveManager(path);}
 bool load();
 bool save()const;
 bool wasCorrupted()const{return bad;}
 int highScore()const{return best;}
 void setHighScore(int n){best=qBound(0,n,999);version=Config::Version;}
 QString recordVersion()const{return version;}
 int difficulty()const{return level;}
 int volume()const{return fx;}
 int musicVolume()const{return bgm;}
 void setDifficulty(int n){level=qBound(0,n,2);}
 void setVolume(int n){fx=qBound(0,n,100);}
 void setMusicVolume(int n){bgm=qBound(0,n,100);}
 QList<GameRecord> records()const{return history;}
 void clearRecords(){history.clear();}
 void addRecord(int n){history.prepend({qBound(0,n,999),QDateTime::currentDateTime()});if(history.size()>10)history.removeLast();}
};
