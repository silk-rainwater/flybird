#include "scorecounter.h"
void ScoreCounter::addPoint(){if(n<Config::MaxScore)emit scoreChanged(++n);}
