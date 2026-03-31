#pragma once

#include "ui_ProjectListUI.h"
#include "ShareHeader.h"
#include "DialogBase.h"

class ProjectEdit;
class ProjectTaskUI;
class ProjectListUI : public DialogBase
{
	Q_OBJECT

public:
	ProjectListUI(QWidget *parent = Q_NULLPTR);
	~ProjectListUI();

	//初始化界面
	virtual void initUI() override;

protected:
	//事件-界面显示
	void showEvent(QShowEvent *);

private slots:
	//接收数据
 	virtual void slotOnTcpRecv(QString) override;
	//查询数据
	void slotQueryData();
	//项目框单击事件
	void slotOnProjectPreviewClicked();
	//项目框双击事件
	void slotOnProjectPreviewDoubleClicked(const ProjectInfo &);
	//编辑项目
	void on_btn_Create_clicked();
	//刷新项目数据
	//void slotRefreshData();
	//显示项目列表界面
	void slotShowProjectList();

private:
	//重新加载项目预览界面
	void reloadUI(const QMap<QString,ProjectInfo> &);

private:
	QMap<QString, ProjectInfo> m_mapProjectInfo;		//所有项目信息
	ProjectEdit * m_pProjectEdit = nullptr;				//项目编辑界面
	ProjectTaskUI * m_pProjectTaskUI = nullptr;			//项目任务界面

	ProjectInfo m_CurrentProject;						//当前选中的项目

	Ui::ProjectListUI ui;
};
