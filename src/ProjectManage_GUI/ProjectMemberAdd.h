#pragma once

#include "DialogBase.h"
#include "ui_ProjectMemberAdd.h"
#include "ShareHeader.h"

class ProjectMemberAdd : public DialogBase
{
	Q_OBJECT

public:
	ProjectMemberAdd(QWidget *parent = Q_NULLPTR);
	~ProjectMemberAdd();

	//初始化界面
	virtual void initUI() override;

	//设置项目信息
	void setProjectInfo(const ProjectInfo &);
protected slots:
	//接收TCP数据
	virtual void slotOnTcpRecv(QString strVal) override;
	//团队成员匹配文本改变
	void slotOnTeamMemberTextChange(const QString &);
	//项目成员匹配文本改变
	void slotOnProjectMemberTextChange(const QString &);

	//团队成员表格双击
	void slotTeamMemberTableDoubleClicked(QTableWidgetItem *item);
	//项目成员表格双击
	void slotProjectMenberTableDelDoubleClicked(QTableWidgetItem *item);

	//获取团队成员信息和项目成员信息
	void slotGetTeamAndProjectMember();
	
	//关闭按钮
	void on_btn_Close_clicked();
private:
	//刷新团队成员成员的表格信息
	void refreshTeamMemberTableUI();
	//刷新项目成员的表格信息k
	void refreshPrijectMemberTableUI();

private:
	//当前项目信息
	ProjectInfo m_CurrentProject;		
	//当前用户所在团队成员信息
	QMap<QString, TeamMember> m_mapTeamMemberInfo;
	//当前项目的成员信息
	QMap<QString, ProjectMember> m_mapProjectMember;

	Ui::ProjectMemberAdd ui;
};
