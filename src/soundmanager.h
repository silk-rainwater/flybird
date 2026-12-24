#pragma once
#include "common.h"
class SoundManager{
 QFile file{":/assets/music.mp3"};
 QAudioOutput out;
 QMediaPlayer player;
 QSoundEffect flap,score,hit;
 int volume=0;
public:
 SoundManager();
 void setEffectVolumePercent(int n);
 void setMusicVolumePercent(int n){out.setVolume(n/100.f);}
 void startBackgroundMusic(){player.play();}
 void setBackgroundMusicPaused(bool p){if(p)player.pause();else player.play();}
 void playFlap(){if(volume)flap.play();}
 void playScore(){if(volume)score.play();}
 void playHit(){if(volume)hit.play();}
};
