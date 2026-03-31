#pragma once

#include "DialogBase.h"
#include "ui_PersionUI.h"
#include "ShareHeader.h"

class TaskEditUI;
class UserMessageUI;
class PersionUI : public DialogBase
{
	Q_OBJECT

public:
	PersionUI(QWidget *parent = Q_NULLPTR);
	~PersionUI();

	//初始化界面信息
	virtual void initUI() override;

protected:
	virtual void showEvent(QShowEvent *);
	//刷新表格
	void refershTable(const QList<TaskInfo> &);

protected slots:
	virtual void slotOnTcpRecv(QString) override;

	//本周点击
	void slotOnRBWeekClicked();
	//本月点击
	void slotOnRBMonthClicked();
	//本年点击
	void slotOnRBYearClicked();

	//任务表格双击事件
	void slotOnItemDoubleClicked(QTableWidgetItem *);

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

	//新建任务
	void on_btn_CreateTask_clicked();
	//个人消息
	void on_btn_Message_clicked();

private:
	//====分页
	int m_iPageRow = 10;		//每页行数
	int m_iCurrentPage = 1;		//当前页
	int m_iAllPage = 1;			//总页数
	int m_iAllCount = 0;		//总数据行数

	QMap<int, TaskInfo> m_mapTaskInfo;				//当前记录的项目任务数据
	QMap<QString, ProjectInfo> m_mapProjectInfo;	//当前记录的项目信息
	QMap<QString, UserInfo> m_mapUserInfo;			//当前记录的用户信息

	//任务编辑界面
	TaskEditUI * m_pTaskEditUI = nullptr;
	//个人消息界面
	UserMessageUI * m_pPersionMessageUI = nullptr;

	Ui::PersionUI ui;
};
