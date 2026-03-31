#pragma once

#include "DialogBase.h"
#include "ui_ProjectEdit.h"
#include "ShareHeader.h"

class ProjectEdit : public DialogBase
{
	Q_OBJECT

public:
	ProjectEdit(QWidget *parent = Q_NULLPTR);
	~ProjectEdit();

	//初始化界面
	virtual void initUI() override;
	//设置项目信息
	void setProjectInfo(const ProjectInfo &);
	
signals:
	void sendRefreshProject();

protected:
	//事件-界面显示
	virtual void showEvent(QShowEvent *event) override;
	//事件-界面隐藏
	virtual void hideEvent(QHideEvent *event) override;

protected slots:
	//接收数据
	virtual void slotOnTcpRecv(QString strVal) override;
	//保存按钮
	void on_btn_Save_clicked();
	//关闭按钮
	void on_btn_Close_clicked();
private:
	QMap<QString, UserInfo> m_mapUserInfo;			//当前记录的用户信息
	ProjectInfo m_CurrentProject;					//当前编辑的用户信息

	Ui::ProjectEdit ui;
};
