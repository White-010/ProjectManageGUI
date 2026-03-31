#pragma once

#include "DialogBase.h"
#include "ui_UserMessageUI.h"

class UserMessageUI : public DialogBase
{
	Q_OBJECT

public:
	UserMessageUI(QWidget *parent = Q_NULLPTR);
	~UserMessageUI();

	virtual void initUI();

private slots:
	virtual void slotOnTcpRecv(QString strVal) override;

	void on_btn_Close_clicked();
private:
	Ui::UserMessageUI ui;
};
