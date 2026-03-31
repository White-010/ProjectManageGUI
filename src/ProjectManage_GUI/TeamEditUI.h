#pragma once

#include "DialogBase.h"
#include "ui_TeamEditUI.h"
#include "ShareHeader.h"

class TeamEditUI : public DialogBase
{
	Q_OBJECT

public:
	TeamEditUI(QWidget *parent = Q_NULLPTR);
	~TeamEditUI();

	//初始化界面
	virtual void initUI() override;
	//设置团队信息
	void setTeamInfo(const TeamInfo &);

signals:
	void sendTeamChange();

protected slots:
	//接收TCP数据
	virtual void slotOnTcpRecv(QString strVal) override;

	//保存按钮
	void on_btn_Save_clicked();
	//关闭
	void on_btn_Close_clicked();

private:
	TeamInfo m_CurrentTeamInfo;

	Ui::TeamEditUI ui;
};
