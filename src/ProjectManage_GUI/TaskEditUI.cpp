#include "Messagebox.h"
#include "TaskEditUI.h"
#include "WnTcpClient.h"
#include "ShareData.h"

TaskEditUI::TaskEditUI(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	initUI();

	m_DataFromUI = UI_UnKnow;
	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
}

TaskEditUI::~TaskEditUI()
{
}

void TaskEditUI::initUI()
{
	//初始化优先级
	ui.le_Title->clear();
	ui.te_Content->clear();
	//任务状态
	ui.cbx_Status->clear();
	QList<TaskStatus> listKey = s_mapDescription_TaskStatus.keys();
	ui.cbx_Status->addItem(s_mapDescription_TaskStatus[TaskStatus::Task_WaitStart], (int)Task_WaitStart);
	ui.cbx_Status->addItem(s_mapDescription_TaskStatus[TaskStatus::Task_Completion], (int)Task_Completion);
	ui.cbx_Status->setCurrentIndex(-1);
	//项目
	ui.cbx_Project->clear();
	//时间
	int nWeekDya = QDate::currentDate().dayOfWeek();
	ui.dt_Start->setDate(QDate::currentDate().addDays(-nWeekDya + 1));
	ui.dt_Start->setTime(QTime(0, 0, 0));
	ui.dt_End->setDate(QDate::currentDate().addDays(8 - nWeekDya));
	ui.dt_End->setTime(QTime(0, 0, 0));
	//执行人
	ui.cbx_UserExec->clear();
	//创建人
	ui.le_UserCreate->setText(g_ConfigInfo.sUserLogininfo.strUserName);
	//优先级
	ui.cbx_Priority->clear();
	QList<TaskPriority> listPriorityKey = s_mapDescription_TaskPriority.keys();
	for (TaskPriority _status : listPriorityKey)
		ui.cbx_Priority->addItem(s_mapDescription_TaskPriority[_status], (int)_status);

	ui.le_PlannedDuration->clear();
	ui.le_ActualDuration->clear();
	ui.le_Score->clear();
	ui.te_TaskActivity->clear();
	ui.le_Activity->clear();
}

void TaskEditUI::setTaskInfo(const TaskInfo & _info, DataFromUI _from)
{
	m_TaskInfo = _info;
	m_DataFromUI = _from;
}

void TaskEditUI::on_btn_Save_clicked()
{
	m_TaskInfo.strTitle = ui.le_Title->text();
	m_TaskInfo.strContent = ui.te_Content->toPlainText();
	if (m_TaskInfo.strTitle.isEmpty())
	{
		Messagebox::information("提示", "请输入任务标题!");
		return;
	}
	if (m_TaskInfo.strContent.isEmpty())
	{
		Messagebox::information("提示", "请输入任务内容!");
		return;
	}

	m_TaskInfo.nTaskStatus = (TaskStatus)ui.cbx_Status->currentData().toInt();
	m_TaskInfo.strProjectName = ui.cbx_Project->currentText();
	m_TaskInfo.dtDateStart = ui.dt_Start->dateTime();
	m_TaskInfo.dtDateEnd = ui.dt_End->dateTime();
	m_TaskInfo.strUserExec = ui.cbx_UserExec->currentData().toString();
	m_TaskInfo.nTaskPriority = (TaskPriority)ui.cbx_Priority->currentData().toInt();
	m_TaskInfo.fPlannedDuration = ui.le_PlannedDuration->text().toFloat();
	m_TaskInfo.fActualDuration = ui.le_ActualDuration->text().toFloat();
	m_TaskInfo.fScore = ui.le_Score->text().toFloat();

	//判断任务状态
	if (m_TaskInfo.nTaskStatus < Task_Completion)
	{
		if (QDateTime::currentDateTime() < m_TaskInfo.dtDateStart)
			m_TaskInfo.nTaskStatus = Task_WaitStart;
		else if (m_TaskInfo.dtDateStart <= QDateTime::currentDateTime() && QDateTime::currentDateTime() < m_TaskInfo.dtDateEnd)
			m_TaskInfo.nTaskStatus = Task_Runing;
		else if (m_TaskInfo.dtDateEnd <= QDateTime::currentDateTime())
			m_TaskInfo.nTaskStatus = Task_TimeOut;
	}

	RequestCmd_TaskOperation _Requst;
	if (m_TaskInfo.nTaskID < 0)
	{
		m_TaskInfo.strUserCreate = g_ConfigInfo.sUserLogininfo.strUserID;
		m_TaskInfo.dtDateCreate = QDateTime::currentDateTime();

		_Requst.nOperationTypeType = Operation_Insert;
	}
	else
	{
		_Requst.nOperationTypeType = Operation_Update;
	}
	_Requst.sTaskInfo = m_TaskInfo;

	QString strCmd = _Requst.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

void TaskEditUI::on_le_Activity_editingFinished()
{
	TaskActivity info;
	info.nTaskID = m_TaskInfo.nTaskID;
	info.dtActivityDateTime = QDateTime::currentDateTime();
	info.strActivityContent = ui.le_Activity->text();;
	info.strCommentUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	if (info.strActivityContent.isEmpty()) return;

	RequestCmd_TaskActivityOperation _Request;
	_Request.nOperationTypeType = Operation_Insert;
	_Request.sTaskActivityInfo = info;

	QString strCmd = _Request.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//关闭
void TaskEditUI::on_btn_Close_clicked()
{
	this->reject();
}

void TaskEditUI::slotGetTaskActivity()
{
	if (m_TaskInfo.nTaskID > 0)
	{
		RequestCmd_TaskActivityQuery _Requst;
		_Requst.nTaskID = m_TaskInfo.nTaskID;
		QString strCmd = _Requst.getCmdFromData();
		WnTcpClient::getInstance()->sendTcpAsync(strCmd);
	}
}

//项目变化时
void TaskEditUI::slotOnProjectChange(int nIndex)
{
	if (nIndex == -1) return;
	QString strProjectName = ui.cbx_Project->currentData().toString();
	if (strProjectName.isEmpty()) return;
	if (m_mapProjectMember.contains(strProjectName))
	{
		QString strText = ui.cbx_UserExec->currentText();
		const QList<ProjectMember> & listProjectMember = m_mapProjectMember[strProjectName];
		//用户信息
		QMap<QString, UserInfo> mapUserInfo;
		ShareData::getInstance()->getUserInfo(mapUserInfo);

		ui.cbx_UserExec->clear();
		for (const ProjectMember & info : listProjectMember)
			ui.cbx_UserExec->addItem(mapUserInfo[info.strUserID].strUserName, info.strUserID);
		ui.cbx_UserExec->setCurrentText(strText);
	}
	else
	{
		RequestCmd_ProjectMemberQuery RequestCmd;
		RequestCmd.strProjectName = strProjectName;
		
		QString strCmd = RequestCmd.getCmdFromData();
		WnTcpClient::getInstance()->sendTcpAsync(strCmd);
	}
}

void TaskEditUI::slotReloadTaskInfoUI()
{
	//用户信息
	QMap<QString, UserInfo> mapUserInfo;
	ShareData::getInstance()->getUserInfo(mapUserInfo);
	//当前用户参与的项目信息
	QMap<QString, ProjectInfo> mapProjectInfo;
	ShareData::getInstance()->getProjectInfo(mapProjectInfo);

	//标题
	ui.le_Title->setText(m_TaskInfo.strTitle);
	//内容
	ui.te_Content->setText(m_TaskInfo.strContent);
	ui.dt_Start->setDateTime(m_TaskInfo.dtDateStart);
	ui.dt_End->setDateTime(m_TaskInfo.dtDateEnd);
	//创建着
	ui.le_UserCreate->setText(mapUserInfo[m_TaskInfo.strUserCreate].strUserName);
	//任务等级
	ui.cbx_Priority->setCurrentIndex(-1);
	ui.cbx_Priority->setCurrentText(s_mapDescription_TaskPriority[m_TaskInfo.nTaskPriority]);
	//评分
	ui.le_PlannedDuration->setText(QString::number(m_TaskInfo.fPlannedDuration));
	ui.le_ActualDuration->setText(QString::number(m_TaskInfo.fActualDuration));
	ui.le_Score->setText(QString::number(m_TaskInfo.fScore));

	//评论信息
	ui.te_TaskActivity->clear();
	//评论发送
	ui.le_Activity->clear();

	m_mapProjectMember.clear();

	ui.le_Title->setEnabled(true);
	ui.te_Content->setEnabled(true);
	ui.cbx_Project->setEnabled(true);
	ui.dt_Start->setEnabled(true);
	ui.dt_End->setEnabled(true);
	ui.cbx_UserExec->setEnabled(true);
	ui.cbx_Priority->setEnabled(true);
	ui.le_PlannedDuration->setEnabled(true);
	ui.le_Score->setEnabled(true);

	//判断为创建还是更新
	if (m_TaskInfo.nTaskID > 0)
	{
		//任务状态
		ui.cbx_Status->clear();
		QList<TaskStatus> listKey = s_mapDescription_TaskStatus.keys();
		int nIndex = -1;
		for (const TaskStatus _status : listKey)
		{
			ui.cbx_Status->addItem(s_mapDescription_TaskStatus[_status], (int)_status);
			if (_status == m_TaskInfo.nTaskStatus)
				nIndex = ui.cbx_Status->count() - 1;
		}
		ui.cbx_Status->setCurrentIndex(nIndex);

		//时间
		ui.dt_Start->setDateTime(m_TaskInfo.dtDateStart);
		ui.dt_End->setDateTime(m_TaskInfo.dtDateEnd);

		//项目列表
		disconnect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TaskEditUI::slotOnProjectChange);
		ui.cbx_Project->clear();
		if (m_DataFromUI == UI_Perision)
		{
			ui.cbx_Project->addItem("个人", "");
			//更新执行着
			ui.cbx_UserExec->clear();
			ui.cbx_UserExec->addItem(mapUserInfo[m_TaskInfo.strUserExec].strUserName, m_TaskInfo.strUserExec);
			ui.cbx_UserExec->setCurrentIndex(-1);
			ui.cbx_UserExec->setEnabled(false);

		}
		else if (m_DataFromUI == UI_Project)
		{
			ui.cbx_UserExec->setEnabled(true);
		}

		//更新项目信息列表
		for (const ProjectInfo & info : mapProjectInfo)
			ui.cbx_Project->addItem(info.strProjectName);
		ui.cbx_Project->setCurrentIndex(-1);
		connect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TaskEditUI::slotOnProjectChange);
		ui.cbx_Project->setCurrentText(m_TaskInfo.strProjectName);

		//判断是否为创建者，是否允许修改任务数据
		if (m_TaskInfo.strUserCreate != g_ConfigInfo.sUserLogininfo.strUserID)
		{
			ui.le_Title->setEnabled(false);
			ui.te_Content->setEnabled(false);
			ui.cbx_Project->setEnabled(false);
			ui.dt_Start->setEnabled(false);
			ui.dt_End->setEnabled(false);
			ui.cbx_UserExec->setEnabled(false);
			ui.cbx_Priority->setEnabled(false);
			ui.le_PlannedDuration->setEnabled(false);
			ui.le_Score->setEnabled(false);
		}

		//获取任务的评论动态信息
		slotGetTaskActivity();
	}
	else
	{
		ui.le_UserCreate->setText(mapUserInfo[g_ConfigInfo.sUserLogininfo.strUserID].strUserName);
		//任务状态
		ui.cbx_Status->clear();
		QList<TaskStatus> listKey = s_mapDescription_TaskStatus.keys();
		ui.cbx_Status->addItem(s_mapDescription_TaskStatus[TaskStatus::Task_WaitStart], (int)Task_WaitStart);
		ui.cbx_Status->addItem(s_mapDescription_TaskStatus[TaskStatus::Task_Completion], (int)Task_Completion);
		ui.cbx_Status->setCurrentIndex(-1);

		//时间
		int nWeekDya = QDate::currentDate().dayOfWeek();
		ui.dt_Start->setDate(QDate::currentDate().addDays(-nWeekDya + 1));
		ui.dt_Start->setTime(QTime(0, 0, 0));
		ui.dt_End->setDate(QDate::currentDate().addDays(7 - nWeekDya));
		ui.dt_End->setTime(QTime(18, 0, 0));

		//如果项目过来的，有项目信息则默认改项目
		disconnect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TaskEditUI::slotOnProjectChange);
		ui.cbx_Project->clear();
		if (m_DataFromUI == UI_Perision)
		{
			ui.cbx_Project->addItem("个人", "");
			//更新执行着
			ui.cbx_UserExec->clear();
			ui.cbx_UserExec->addItem(mapUserInfo[m_TaskInfo.strUserExec].strUserName, m_TaskInfo.strUserExec);
			ui.cbx_UserExec->setCurrentIndex(0);
			ui.cbx_UserExec->setEnabled(false);

		}
		else if (m_DataFromUI == UI_Project)
		{
			for (const ProjectInfo & info : mapProjectInfo)
			{
				//如果为项目的管理者，则可以添加该项目的任务
				if (info.strManangeUser == g_ConfigInfo.sUserLogininfo.strUserID)
					ui.cbx_Project->addItem(info.strProjectName, info.strProjectName);
			}
			connect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TaskEditUI::slotOnProjectChange);
			ui.cbx_Project->setCurrentIndex(-1);
			ui.cbx_UserExec->setEnabled(true);
		}
	}
}

void TaskEditUI::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);
	if (_CmdID == Request_TaskOperation)
	{
		RequestCmd_TaskOperation info;
		info.getDataFromJson(strVal);
		if (info.nRet == 1)
		{
			emit sendTaskInfoChange();

			if (info.sTaskInfo.nTaskID <= 0)
			{
				//初始化优先级
				ui.le_Title->clear();
				ui.te_Content->clear();
				ui.le_PlannedDuration->clear();
				ui.le_ActualDuration->clear();
				ui.le_Score->clear();

				TaskInfo _info;
				_info.strProjectName = m_TaskInfo.strProjectName;
				m_TaskInfo = _info;
			}
			else
			{
				slotGetTaskActivity();
			}
		}
		else
		{
			Messagebox::information("提示", "任务添加/修改失败！");
		}
	}
	else if (_CmdID == Request_TaskActivityOperation)
	{
		RequestCmd_TaskActivityOperation info;
		info.getDataFromJson(strVal);
		if (info.nRet == 1)
		{
			ui.le_Activity->clear();
			QList<TaskActivity> lstTaskActibity;
			lstTaskActibity << info.sTaskActivityInfo;
			appendTaskActivity(lstTaskActibity);
		}
		else
		{
			Messagebox::information("提示", "评论发表失败！");
		}
	}
	else if (_CmdID == Request_TaskActivityQuery)
	{
		RequestCmd_TaskActivityQuery info;
		info.getDataFromJson(strVal);
		if (info.nRet == 1)
		{
			m_listTaskActivity = info.listInfo;
			refreshTaskActivity();
		}
		else
		{
			Messagebox::information("提示", "评论获取失败！");
		}
	}
	else if (_CmdID == Request_ProjectMemberQuery)
	{
		RequestCmd_ProjectMemberQuery RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		if (RequestCmd.nRet == 0 || RequestCmd.strProjectName.isEmpty()) return;
		m_mapProjectMember[RequestCmd.strProjectName] = RequestCmd.listInfo;
		//用户信息
		QMap<QString, UserInfo> mapUserInfo;
		ShareData::getInstance()->getUserInfo(mapUserInfo);

		ui.cbx_UserExec->clear();
		for (const ProjectMember & info : RequestCmd.listInfo)
			ui.cbx_UserExec->addItem(mapUserInfo[info.strUserID].strUserName, info.strUserID);
		ui.cbx_UserExec->setCurrentIndex(-1);
	}
}

void TaskEditUI::showEvent(QShowEvent *event)
{
	//重新加载任务信息
	QTimer::singleShot(100, this, &TaskEditUI::slotReloadTaskInfoUI);

	return DialogBase::showEvent(event);
}

void TaskEditUI::hideEvent(QHideEvent *event)
{
	m_DataFromUI = UI_UnKnow;
	return DialogBase::hideEvent(event);
}

//更新动态与评论
void TaskEditUI::refreshTaskActivity()
{
	ui.te_TaskActivity->clear();
	QMap<QString, UserInfo> _mapUser;
	ShareData::getInstance()->getUserInfo(_mapUser);
	for (const auto & info : m_listTaskActivity)
	{
		QString strUserName = info.strCommentUserID;
		if (_mapUser.contains(info.strCommentUserID))
			strUserName = _mapUser[info.strCommentUserID].strUserName;

		QString strText = QString("%1 %2\n%3").arg(strUserName).arg(info.dtActivityDateTime.toString("yyyy-MM-dd hh:mm:ss")).arg(info.strActivityContent);
		ui.te_TaskActivity->append(strText);
		m_listTaskActivity.append(info);
	}
}

//追加更新与评论
void TaskEditUI::appendTaskActivity(const QList<TaskActivity> & listTaskActivity)
{
	QMap<QString, UserInfo> _mapUser;
	ShareData::getInstance()->getUserInfo(_mapUser);
	for (const auto & info : listTaskActivity)
	{
		QString strUserName = info.strCommentUserID;
		if (_mapUser.contains(info.strCommentUserID))
			strUserName = _mapUser[info.strCommentUserID].strUserName;

		QString strText = QString("%1 %2\n%3").arg(strUserName).arg(info.dtActivityDateTime.toString("yyyy-MM-dd hh:mm:ss")).arg(info.strActivityContent);
		ui.te_TaskActivity->append(strText);
		m_listTaskActivity.append(info);
	}
}
