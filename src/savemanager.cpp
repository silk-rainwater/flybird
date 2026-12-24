#include "savemanager.h"
bool SaveManager::load(){
 resetToDefaults();
 QFile f(path);
 if(!f.exists())return true;
 if(!f.open(QIODevice::ReadOnly))return false;
 auto j=QJsonDocument::fromJson(f.readAll()).object();
 auto fail=[this](){resetToDefaults();bad=true;return false;};
 auto valid=[](QJsonValue a,int max){return a.toInt(-1)>=0&&a.toInt(-1)<=max;};
 if(j["magic"]!="FLYBIRD"||j["format"].toInt()!=1||j["recordVersion"].toString().isEmpty()
 ||!valid(j["highScore"],999)||!valid(j["difficulty"],2)||!valid(j["volume"],100)
 ||(j.contains("musicVolume")&&!valid(j["musicVolume"],100))
 ||!j["records"].isArray()||j["records"].toArray().size()>10)return fail();
 for(auto v:j["records"].toArray()){
  auto r=v.toObject();auto time=QDateTime::fromString(r["time"].toString(),Qt::ISODate);
  if(!valid(r["score"],999)||!time.isValid())return fail();
  history.append({r["score"].toInt(),time});
 }
 version=j["recordVersion"].toString();best=j["highScore"].toInt();level=j["difficulty"].toInt();
 fx=j["volume"].toInt();bgm=j["musicVolume"].toInt(fx);return true;
}
bool SaveManager::save()const{
 QJsonArray a;
 for(auto r:history)a.append(QJsonObject{{"score",r.score},{"time",r.time.toString(Qt::ISODate)}});
 auto bytes=QJsonDocument(QJsonObject{{"magic","FLYBIRD"},{"format",1},{"highScore",best},
 {"recordVersion",version},{"difficulty",level},{"volume",fx},{"musicVolume",bgm},{"records",a}}).toJson();
 QDir().mkpath(QFileInfo(path).absolutePath());
 QSaveFile f(path);if(f.open(QIODevice::WriteOnly)&&f.write(bytes)==bytes.size()&&f.commit())return true; qWarning()<<path<<f.errorString();return false;
}

