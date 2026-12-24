#include "gameview.h"
GameView::GameView(){
 setWindowTitle("FlyBird");setMinimumSize(200,300);
 setScene(new QGraphicsScene(0,0,400,600,this));
 setBackgroundBrush(QColor("#70c5ce"));setFrameStyle(0);
 setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
 c=new GameController(scene(),this);resize(400,600);
}
void GameView::keyPressEvent(QKeyEvent* e){
 if(e->isAutoRepeat())return;
 switch(e->key()){
 case Qt::Key_Space:c->flapOrStart();break;
 case Qt::Key_P:c->togglePause();break;
 case Qt::Key_H:c->toggleHighScoreView();break;
 case Qt::Key_S:if(c->canConfigure())openSettingsDialog();break;
 case Qt::Key_Escape:close();break;
 }
}
void GameView::openSettingsDialog(){
 QDialog d(this);d.setWindowTitle("飞行设置");d.setMinimumWidth(320);
 QFormLayout form(&d);QComboBox level;level.addItems({"简单","普通","困难"});level.setCurrentIndex(c->difficulty());
 form.addRow("难度",&level);
 QSlider fx(Qt::Horizontal),music(Qt::Horizontal);
 for(auto p:{&fx,&music}){p->setRange(0,100);p->setValue(p==&fx?c->effectVolume():c->musicVolume());
 auto label=new QLabel;auto update=[p,label](){label->setText(QString("%1%").arg(p->value()));};update();
 connect(p,&QSlider::valueChanged,label,update);
 auto row=new QHBoxLayout;row->addWidget(p);row->addWidget(label);form.addRow(p==&fx?"音效":"背景音乐",row);}
 QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
 buttons.button(QDialogButtonBox::Ok)->setText("确定");buttons.button(QDialogButtonBox::Cancel)->setText("取消");
 connect(&buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);
 connect(&buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);form.addRow(&buttons);
 if(d.exec()&&!c->applySettings(level.currentIndex(),fx.value(),music.value()))
 QMessageBox::warning(this,"FlyBird","无法写入存档，设置仅在本次运行有效。");
}
