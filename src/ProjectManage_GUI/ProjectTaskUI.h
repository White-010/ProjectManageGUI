#pragma once

#include "DialogBase.h"
#include "ui_ProjectTaskUI.h"
#include "ShareHeader.h"

class TaskEditUI;
class ProjectEdit;
class ProjectMemberAdd;
class ProjectTaskUI : public DialogBase
{
	Q_OBJECT

public:
	ProjectTaskUI(QWidget *parent = Q_NULLPTR);
	~ProjectTaskUI();

	//初始化界面
	void initUI() override;
	//设置项目信息
	void setProjectInfo(const ProjectInfo & info);

signals:
	void sendShowProjectList();

protected:
	//事件-界面显示
	void showEvent(QShowEvent *event) override;
	//刷新表格
	void refershTable(const QList<TaskInfo> &);

protected slots:
	//数据接收
	virtual void slotOnTcpRecv(QString) override;

	//本周点击
	void slotOnRBWeekClicked();
	//本月点击
	void slotOnRBMonthClicked();
	//本年点击
	void slotOnRBYearClicked();

	//任务表格双击事件
	void slotOnItemDoubleClicked(QTableWidgetItem *);

	//项目编辑
	void on_btn_ProjectEdit_clicked();

	//成员查看
	void on_btn_ProjectMember_clicked();

	//项目删除
	void btn_ProjectDel_clicked();

private slots:
	//查询数据
	void slotQueryData();

	//========分页====
	//当前页显示行
	void on_le_Row_editingFinished();
	//首页
	void on_btn_FirstPage_clicked();
	//上一页
	void on_btn_upPage_clicked();
	//下一页
	void on_btn_NextPage_clicked();
	//跳转页
	void on_btn_Jump_clicked();
	//尾页
	void on_btn_LastPage_clicked();

	//保存项目信息
	void on_btn_Save_clicked();
	//编辑任务信息
	void on_btn_CreateTask_clicked();
	//返回项目列表
	void on_btn_Back_clicked();

private:

	//====分页
	int m_iPageRow = 10;		//每页行数
	int m_iCurrentPage = 1;		//当前页
	int m_iAllPage = 1;			//总页数
	int m_iAllCount = 0;		//总数据行数
	
	ProjectInfo m_CurrentProject;					//当前项目信息
	TaskEditUI * m_pTaskEditUI = nullptr;			//任务编辑界面
	ProjectEdit * m_pProjectEditUI = nullptr;		//项目编辑界面
	ProjectMemberAdd * m_pProjectMemberAdd = nullptr;	//项目成员添加修改

	QMap<int, TaskInfo> m_mapTaskInfo;				//当前记录的项目任务数据
	QMap<QString, ProjectInfo> m_mapProjectInfo;	//当前记录的项目信息
	QMap<QString, UserInfo> m_mapUserInfo;			//当前记录的用户信息

	Ui::ProjectTaskUI ui;
};
