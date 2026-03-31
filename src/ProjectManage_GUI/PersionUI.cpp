#include "PersionUI.h"
#include "WnTcpClient.h"
#include "ShareData.h"
#include "TaskEditUI.h"
#include "UserMessageUI.h"

PersionUI::PersionUI(QWidget *parent)
	: DialogBase(parent)
{
	ui.setupUi(this);
	initUI();

	connect(ui.rb_AllStatus, &QRadioButton::clicked, this, &PersionUI::slotQueryData);
	connect(ui.rb_WaitStart, &QRadioButton::clicked, this, &PersionUI::slotQueryData);
	connect(ui.rb_Runing, &QRadioButton::clicked, this, &PersionUI::slotQueryData);
	connect(ui.rb_Completion, &QRadioButton::clicked, this, &PersionUI::slotQueryData);
	connect(ui.rb_TimeOut, &QRadioButton::clicked, this, &PersionUI::slotQueryData);
	connect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PersionUI::slotQueryData);
	connect(ui.le_Search, &QLineEdit::editingFinished, this, &PersionUI::slotQueryData);
	connect(ui.dt_Start, &QDateTimeEdit::editingFinished, this, &PersionUI::slotQueryData);
	connect(ui.dt_End, &QDateTimeEdit::editingFinished, this, &PersionUI::slotQueryData);

	connect(ui.rb_AllTime, &QRadioButton::clicked, this, &PersionUI::slotQueryData);
	//connect(ui.rb_Custom, &QRadioButton::clicked, this, &PersionUI::slotQueryData);
	connect(ui.rb_Week, &QRadioButton::clicked, this, &PersionUI::slotOnRBWeekClicked);
	connect(ui.rb_Month, &QRadioButton::clicked, this, &PersionUI::slotOnRBMonthClicked);
	connect(ui.rb_Yard, &QRadioButton::clicked, this, &PersionUI::slotOnRBYearClicked);

	connect(ui.tw_Task,&QTableWidget::itemDoubleClicked,this,&PersionUI::slotOnItemDoubleClicked);
}

PersionUI::~PersionUI()
{
}

void PersionUI::initUI()
{
	QStringList listHead;
	listHead << "任务编号" << "项目名称" << "任务状态" << "任务标题" << "任务内容" << "创建日期" << "开始日期" << "结束日期" << "执行人"
		<< "创建人" << "优先级" << "规划时长" << "实际时长" << "得分";
	ui.tw_Task->setColumnCount(listHead.size());
	ui.tw_Task->setHorizontalHeaderLabels(listHead);

	m_pTaskEditUI = new TaskEditUI(this);
	connect(m_pTaskEditUI, &TaskEditUI::sendTaskInfoChange, this, &PersionUI::slotQueryData);
	m_pTaskEditUI->hide();

	m_pPersionMessageUI = new UserMessageUI(this);
	m_pPersionMessageUI->hide();

	ui.rb_Runing->setChecked(true);
	ui.rb_Week->setChecked(true);
	m_iPageRow = 15;
	ui.le_Row->setText(QString::number(m_iPageRow));

	int nWeekDya = QDate::currentDate().dayOfWeek();
	ui.dt_Start->setDate(QDate::currentDate().addDays(-nWeekDya + 1));
	ui.dt_Start->setTime(QTime(0, 0, 0));
	ui.dt_End->setDate(QDate::currentDate().addDays(8 - nWeekDya));
	ui.dt_End->setTime(QTime(0, 0, 0));
}

//刷新表格
void PersionUI::refershTable(const QList<TaskInfo> & listInfo)
{
	int nRow = ui.tw_Task->rowCount();
	for (int i = 0; i < listInfo.size(); i++)
	{
		const TaskInfo & info = listInfo[i];
		if (i >= nRow)
		{
			ui.tw_Task->insertRow(i);

			//任务ID
			QTableWidgetItem * pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.nTaskID));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 0, pItem);

			//项目ID
			pItem = new QTableWidgetItem();
			pItem->setText(info.strProjectName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 1, pItem);

			//任务状态
			pItem = new QTableWidgetItem();
			pItem->setText(s_mapDescription_TaskStatus[info.nTaskStatus]);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 2, pItem);

			//任务标题
			pItem = new QTableWidgetItem();
			pItem->setText(info.strTitle);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 3, pItem);

			//任务内容
			pItem = new QTableWidgetItem();
			pItem->setText(info.strContent);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 4, pItem);

			//任务创建日期
			pItem = new QTableWidgetItem();
			pItem->setText(info.dtDateCreate.toString("yyyy-MM-dd"));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 5, pItem);

			//任务开始日期
			pItem = new QTableWidgetItem();
			pItem->setText(info.dtDateStart.toString("yyyy-MM-dd"));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 6, pItem);

			//任务结束日期
			pItem = new QTableWidgetItem();
			pItem->setText(info.dtDateEnd.toString("yyyy-MM-dd"));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 7, pItem);

			//任务执行人
			pItem = new QTableWidgetItem();
			pItem->setText(m_mapUserInfo[info.strUserExec].strUserName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 8, pItem);

			//任务创建人
			pItem = new QTableWidgetItem();
			pItem->setText(m_mapUserInfo[info.strUserCreate].strUserName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 9, pItem);

			//任务优先级
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.nTaskPriority));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 10, pItem);

			//任务规划时长
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.fPlannedDuration));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 11, pItem);

			//任务实际使用
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.fActualDuration));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 12, pItem);

			//任务实际得分
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.fScore));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 13, pItem);
		}
		else
		{
			//任务ID
			QTableWidgetItem * pItem = ui.tw_Task->item(i, 0);
			pItem->setText(QString::number(info.nTaskID));

			//项目ID
			pItem = ui.tw_Task->item(i, 1);
			pItem->setText(info.strProjectName);

			//任务状态
			pItem = ui.tw_Task->item(i, 2);
			pItem->setText(s_mapDescription_TaskStatus[info.nTaskStatus]);

			//任务标题
			pItem = ui.tw_Task->item(i, 3);
			pItem->setText(info.strTitle);

			//任务内容
			pItem = ui.tw_Task->item(i, 4);
			pItem->setText(info.strContent);

			//任务创建日期
			pItem = ui.tw_Task->item(i, 5);
			pItem->setText(info.dtDateCreate.toString("yyyy-MM-dd"));

			//任务开始日期
			pItem = ui.tw_Task->item(i, 6);
			pItem->setText(info.dtDateStart.toString("yyyy-MM-dd"));

			//任务结束日期
			pItem = ui.tw_Task->item(i, 7);
			pItem->setText(info.dtDateEnd.toString("yyyy-MM-dd"));

			//任务执行人
			pItem = ui.tw_Task->item(i, 8);
			pItem->setText(m_mapUserInfo[info.strUserExec].strUserName);

			//任务创建人
			pItem = ui.tw_Task->item(i, 9);
			pItem->setText(m_mapUserInfo[info.strUserCreate].strUserName);

			//任务优先级
			pItem = ui.tw_Task->item(i, 10);
			pItem->setText(QString::number(info.nTaskPriority));

			//任务规划时长
			pItem = ui.tw_Task->item(i, 11);
			pItem->setText(QString::number(info.fPlannedDuration));

			//任务实际使用
			pItem = ui.tw_Task->item(i, 12);
			pItem->setText(QString::number(info.fActualDuration));

			//任务实际得分
			pItem = ui.tw_Task->item(i, 13);
			pItem->setText(QString::number(info.fScore));
		}
	}
	//多余的行直接移除掉
	if (nRow > listInfo.size())
	{
		for (int i = listInfo.size(); i < nRow; i++)
			ui.tw_Task->removeRow(listInfo.size());
	}
}

void PersionUI::showEvent(QShowEvent * event)
{
	ShareData::getInstance()->getUserInfo(m_mapUserInfo);
	ShareData::getInstance()->getProjectInfo(m_mapProjectInfo);

	//更新项目信息列表
	disconnect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PersionUI::slotQueryData);
	QString strProjectName = ui.cbx_Project->currentText();
	ui.cbx_Project->clear();
	ui.cbx_Project->addItem("全部", 0);
	int nIndex = 0;
	for (const ProjectInfo & info : m_mapProjectInfo)
	{
		ui.cbx_Project->addItem(info.strProjectName, info.strProjectName);
		if (strProjectName == info.strProjectName)
			nIndex = ui.cbx_Project->count() - 1;
	}
	ui.cbx_Project->setCurrentIndex(nIndex);
	connect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PersionUI::slotQueryData);

	if (m_mapTaskInfo.size() == 0)
		slotQueryData();
	return DialogBase::showEvent(event);
}

void PersionUI::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);

	if (_CmdID == Request_TaskQuery)
	{
		RequestCmd_TaskQuery RequestInfo;
		RequestInfo.getDataFromJson(strVal);

		m_iAllCount = RequestInfo.nCount;
		m_iAllPage = m_iAllCount / m_iPageRow;
		if (m_iAllCount % m_iPageRow > 0)
			m_iAllPage++;
		if (m_iAllPage == 0)
			m_iAllPage = 1;
		ui.lb_CurrPage->setToolTip(QString::number(m_iAllPage));
		ui.lb_CurrPage->setText(QString("%1/%2页").arg(m_iCurrentPage).arg(m_iAllPage));

		for (TaskInfo & _info : RequestInfo.listTask)
			m_mapTaskInfo[_info.nTaskID] = _info;
		refershTable(RequestInfo.listTask);
	}
	else if (strVal == Request_ProjectQuery)
	{
		//ShareData::getInstance()->setProjectInfo()
	}
}

void PersionUI::slotOnRBWeekClicked()
{
	int nWeekDya = QDate::currentDate().dayOfWeek();
	ui.dt_Start->setDate(QDate::currentDate().addDays(-nWeekDya + 1));
	ui.dt_Start->setTime(QTime(0, 0, 0));
	ui.dt_End->setDate(QDate::currentDate().addDays(8 - nWeekDya));
	ui.dt_End->setTime(QTime(0, 0, 0));

	slotQueryData();
}

void PersionUI::slotOnRBMonthClicked()
{
	ui.dt_Start->setDate(QDate(QDate::currentDate().year(), QDate::currentDate().month(), 1));
	ui.dt_Start->setTime(QTime(0, 0, 0));
	ui.dt_End->setDate(QDate(QDate::currentDate().addMonths(1).year(), QDate::currentDate().addMonths(1).month(), 1));
	ui.dt_End->setTime(QTime(0, 0, 0));

	slotQueryData();
}

void PersionUI::slotOnRBYearClicked()
{
	ui.dt_Start->setDate(QDate(QDate::currentDate().year(), 1, 1));
	ui.dt_Start->setTime(QTime(0, 0, 0));

	ui.dt_End->setDate(QDate(QDate::currentDate().addYears(1).year(), 1, 1));
	ui.dt_End->setTime(QTime(0, 0, 0));
	slotQueryData();
}

void PersionUI::slotOnItemDoubleClicked(QTableWidgetItem * pItem)
{
	int nRow = ui.tw_Task->row(pItem);
	int nTaskID = ui.tw_Task->item(nRow, 0)->text().toInt();
	if (m_mapTaskInfo.contains(nTaskID))
	{
		m_pTaskEditUI->setTaskInfo(m_mapTaskInfo[nTaskID],DataFromUI::UI_Perision);
		m_pTaskEditUI->exec();
	}
}

//当前页显示行
void PersionUI::on_le_Row_editingFinished()
{
	int _PageRow = ui.le_Row->text().toInt();
	if (_PageRow <= 0)
	{
		ui.le_Row->setText(QString::number(m_iPageRow));
		return;
	}

	//每页行数量
	m_iPageRow = _PageRow;
	slotQueryData();
}

//首页
void PersionUI::on_btn_FirstPage_clicked()
{
	m_iCurrentPage = 1;
	ui.le_Jump->setText(QString::number(m_iCurrentPage));
	slotQueryData();
}

//上一页
void PersionUI::on_btn_upPage_clicked()
{
	if (m_iCurrentPage > 1)
	{
		m_iCurrentPage--;
		ui.le_Jump->setText(QString::number(m_iCurrentPage));
		slotQueryData();
	}
}

//下一页
void PersionUI::on_btn_NextPage_clicked()
{
	if (m_iCurrentPage < m_iAllPage)
	{
		m_iCurrentPage++;
		ui.le_Jump->setText(QString::number(m_iCurrentPage));
		slotQueryData();
	}
}

//跳转页
void PersionUI::on_btn_Jump_clicked()
{
	int nJump = ui.le_Jump->text().toInt();
	if (nJump > m_iAllPage)
	{
		nJump = m_iAllPage;
		ui.le_Jump->setText(QString::number(nJump));
	}
	else if (nJump <= 0)
	{
		nJump = 1;
		ui.le_Jump->setText(QString::number(nJump));
	}
	m_iCurrentPage = nJump;
	slotQueryData();
}

//尾页
void PersionUI::on_btn_LastPage_clicked()
{
	m_iCurrentPage = m_iAllPage;
	ui.le_Jump->setText(QString::number(m_iCurrentPage));
	slotQueryData();
}

//新建任务
void PersionUI::on_btn_CreateTask_clicked()
{
	TaskInfo info;
	info.strUserExec = g_ConfigInfo.sUserLogininfo.strUserID;
	m_pTaskEditUI->setTaskInfo(info, DataFromUI::UI_Perision);
	m_pTaskEditUI->exec();
}

//个人消息
void PersionUI::on_btn_Message_clicked()
{
	m_pPersionMessageUI->exec();
}

void PersionUI::slotQueryData()
{
	RequestCmd_TaskQuery info;
	//用户ID
	info.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	//项目ID
	if (ui.cbx_Project->currentIndex() > 0)
		info.strProjectName = ui.cbx_Project->currentText();
	//筛选条件-任务状态
	if (ui.rb_AllStatus->isChecked())
		info.Conditions_Status = Task_UnKnow;
	else if (ui.rb_WaitStart->isChecked())
		info.Conditions_Status = Task_WaitStart;
	else if (ui.rb_Runing->isChecked())
		info.Conditions_Status = Task_Runing;
	else if (ui.rb_Completion->isChecked())
		info.Conditions_Status = Task_Completion;
	else if (ui.rb_TimeOut->isChecked())
		info.Conditions_Status = Task_TimeOut;

	// 筛选条件-时间
	if (!ui.rb_AllTime->isChecked())
	{
		info.Conditions_DateStart = ui.dt_Start->dateTime().toTime_t();
		info.Conditions_DateEnd = ui.dt_End->dateTime().toTime_t();
	}
	//筛选条件-任务内容模糊查询
	info.Conditions_ContentFuzzyQuery = ui.le_Search->text();
	//筛选条件-第几页
	info.Conditions_Page = m_iCurrentPage;
	//筛选条件-一页几行
	info.Conditions_PageRow = m_iPageRow;

	QString strCmd = info.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}
