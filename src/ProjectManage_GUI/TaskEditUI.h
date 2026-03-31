#pragma once

#include "DialogBase.h"
#include "ui_TaskEditUI.h"
#include "ShareHeader.h"

class TaskEditUI : public DialogBase
{
	Q_OBJECT

public:
	TaskEditUI(QWidget *parent = Q_NULLPTR);
	~TaskEditUI();

	//初始化界面
	void initUI() override;
	//设置任务信息
	void setTaskInfo(const TaskInfo& _info, DataFromUI);

signals:
	void sendTaskInfoChange();

protected slots:
	//接收TCP数据
	virtual void slotOnTcpRecv(QString) override;
	//保存按钮
	void on_btn_Save_clicked();
	//评论信息发送
	void on_le_Activity_editingFinished();
	//关闭
	void on_btn_Close_clicked();

	//获取任务评论信息
	void slotGetTaskActivity();
	//项目变化时
	void slotOnProjectChange(int);

	//根据任务信息加载界面
	void slotReloadTaskInfoUI();
protected:
	//事件-界面显示
	virtual void showEvent(QShowEvent *event) override;
	//事件-界面隐藏
	virtual void hideEvent(QHideEvent *event) override;
	//更新动态与评论
	void refreshTaskActivity();
	//追加更新与评论
	void appendTaskActivity(const QList<TaskActivity> &);

private:
	QMap<QString, QList<ProjectMember>> m_mapProjectMember;
	DataFromUI m_DataFromUI;
	TaskInfo m_TaskInfo;
	QList<TaskActivity> m_listTaskActivity;

	Ui::TaskEditUI ui;
};
