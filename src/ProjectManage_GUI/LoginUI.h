#pragma once

#include <QKeyEvent>

#include "DialogBase.h"
#include "ui_LoginUI.h"
#include "ShareHeader.h"

class LoginUI : public DialogBase
{
	Q_OBJECT

public:
	LoginUI(QWidget *parent = Q_NULLPTR);
	~LoginUI();

	//初始化界面
	virtual void initUI() override;

protected:
	virtual void showEvent(QShowEvent *) override;
	virtual void keyPressEvent(QKeyEvent *) override;

protected slots:
	//接收tcp数据
	virtual void slotOnTcpRecv(QString);

	//转到注册界面
	void on_btn_Register_clicked();
	//注册用户
	void on_btn_RegisterSave_clicked();
	//返回到登录界面
	void on_btn_Back_clicked();
	//用户登录
	void on_btn_Login_clicked();
	//关闭窗口
	void on_btn_Close_clicked();
private:

	Ui::LoginUI ui;
};
