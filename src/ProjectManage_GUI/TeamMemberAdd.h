#pragma once

#include "DialogBase.h"
#include "ui_TeamMemberAdd.h"
#include "ShareHeader.h"

class TeamMemberAdd : public DialogBase
{
	Q_OBJECT

public:
	TeamMemberAdd(QWidget *parent = Q_NULLPTR);
	~TeamMemberAdd();

	//初始化界面
	virtual void initUI() override;
	//设置当前团队信息
	void setTeamInfo(const TeamInfo &);

signals:
	//信号-团队成员发生改变
	void sendTeamMemberChange();

protected:
	//事件-界面显示
	virtual void showEvent(QShowEvent *event) override;
	//重新加载表格的数据
	void relaodTableWidgetData();

protected slots:
	//关闭
	void on_btn_Close_clicked();

	//接收tcp数据
	virtual void slotOnTcpRecv(QString strVal) override;
	//查找用户
	void on_btn_Search_clicked();
	//表格双击事件
	void slotOnTableWidgetDoubleClicked(QTableWidgetItem *);

private:
	QMap<QString, UserAssociatedInfo> m_mapUserAssociatedInfo;
	TeamInfo m_TeamInfo;

	Ui::TeamMemberAdd ui;
};
