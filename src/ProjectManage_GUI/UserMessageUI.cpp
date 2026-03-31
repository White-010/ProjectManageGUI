#include "UserMessageUI.h"

UserMessageUI::UserMessageUI(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	initUI();
	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
}

UserMessageUI::~UserMessageUI()
{
}

void UserMessageUI::initUI()
{

}

void UserMessageUI::slotOnTcpRecv(QString strVal)
{

}

void UserMessageUI::on_btn_Close_clicked()
{
	this->reject();
}
