#include "bird.h"
void Bird::step(qreal dt){
 if(dt<=0)return;
 v=qMin(v+1800*dt,760.0);
 setY(y()+v*dt);
 setPixmap(v<0?up:down);
}
