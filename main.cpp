#include "gameview.h"
int main(int argc,char** argv){
 QApplication app(argc,argv);app.setApplicationName("FlyBird");
 GameView view;view.show();return app.exec();
}
