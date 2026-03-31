#pragma once

#include <QWidget>
#include "ui_SystemSetUI.h"
#include "ShareData.h"

class SystemSetUI : public QWidget
{
	Q_OBJECT

public:
	SystemSetUI(QWidget *parent = Q_NULLPTR);
	~SystemSetUI();

signals:
	void sendQuitUser();

protected slots:
	

	//退出账号
	void on_btn_QuitUser_clicked();

private:
	Ui::SystemSetUI ui;
};
