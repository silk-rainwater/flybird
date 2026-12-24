#pragma once
#include "common.h"
namespace Config {
constexpr int GroundY=470, MaxScore=999, MaxRecords=10;
constexpr auto Version="1.0";
struct Profile {int gap,width,baseSpeed,maxSpeed;};
inline Profile difficultyProfile(int n){
 constexpr Profile p[]={{190,48,125,225},{160,52,150,270},{135,60,180,310}};
 return p[qBound(0,n,2)];
}
}
