#include "soundmanager.h"
SoundManager::SoundManager(){
 flap.setSource(QUrl("qrc:/assets/0.wav"));score.setSource(QUrl("qrc:/assets/1.wav"));hit.setSource(QUrl("qrc:/assets/2.wav"));
 if(!file.open(QIODevice::ReadOnly))return;
player.setAudioOutput(&out);player.setLoops(QMediaPlayer::Infinite);
 player.setSourceDevice(&file,QUrl("qrc:/assets/music.mp3"));
}
void SoundManager::setEffectVolumePercent(int n){
 volume=n;for(auto s:{&flap,&score,&hit})s->setVolume(n/100.f);
}

