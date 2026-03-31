#include "Messagebox.h"
#include "TeamUI.h"
#include "TeamEditUI.h"
#include "TeamMemberAdd.h"
#include "ShareData.h"
#include "WnTcpClient.h"

TeamUI::TeamUI(QWidget *parent)
	: DialogBase(parent)
{
	ui.setupUi(this);
	initUI();

	connect(ui.rb_All, &QRadioButton::clicked, this, &TeamUI::slotQueryData);
	connect(ui.rb_Done, &QRadioButton::clicked, this, &TeamUI::slotQueryData);
	connect(ui.rb_Undone, &QRadioButton::clicked, this, &TeamUI::slotQueryData);
	connect(ui.cbx_TeamMember, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TeamUI::slotQueryData);
	connect(ui.cbx_Project, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TeamUI::slotQueryData);
	connect(ui.rb_Week, &QRadioButton::clicked, this, &TeamUI::slotQueryData);
	connect(ui.rb_Month, &QRadioButton::clicked, this, &TeamUI::slotQueryData);
	connect(ui.rb_Yard, &QRadioButton::clicked, this, &TeamUI::slotQueryData);
	connect(ui.rb_Custom, &QRadioButton::clicked, this, &TeamUI::slotQueryData);
	connect(ui.dt_Start, &QDateTimeEdit::editingFinished, this, &TeamUI::slotQueryData);
	connect(ui.dt_End, &QDateTimeEdit::editingFinished, this, &TeamUI::slotQueryData);
}

TeamUI::~TeamUI()
{
}

//初始化界面
void TeamUI::initUI()
{
	//成员查看界面
	QStringList listHeader;
	listHeader << "用户账号" << "用户名称" << "职位" << "参与项目数" << "当前任务数" << "超时任务数";
	ui.tw_TeamMember->setColumnCount(listHeader.size());
	ui.tw_TeamMember->setHorizontalHeaderLabels(listHeader);

	listHeader.clear();
	listHeader << "人员名称" << "项目名称" << "任务状态" << "任务标题" << "任务内容" << "创建日期" << "开始日期" << "结束日期" << "执行人"
		<< "创建人" << "优先级" << "规划时长" << "实际时长" << "得分";
	ui.tw_Task->setColumnCount(listHeader.size());
	ui.tw_Task->setHorizontalHeaderLabels(listHeader);

	//团队修改界面
	m_pTeamEdit = new TeamEditUI;
	connect(m_pTeamEdit, &TeamEditUI::sendTeamChange, this, &TeamUI::slotloadTeanData);
	m_pTeamEdit->hide();

	//团队成员新增界面
	m_pTeamMemberAdd = new TeamMemberAdd;
	connect(m_pTeamMemberAdd, &TeamMemberAdd::sendTeamMemberChange, this, &TeamUI::slotloadTeanData);
	m_pTeamMemberAdd->hide();

	ui.widget_top->hide();
	ui.stackedWidget->setCurrentIndex(0);
}

//事件-界面显示
void TeamUI::showEvent(QShowEvent *event)
{
	ui.btn_Statistics->setText("统计");
	ui.sw_Chart->setCurrentIndex(0);

	QTimer::singleShot(50, this, &TeamUI::slotloadTeanData);
	return DialogBase::showEvent(event);
}

void TeamUI::initCharts()
{
	m_BarChar = new QChart();
	m_BarChar->setTitle("料场储量(吨)");  //设置表格头
	m_BarChar->setAnimationOptions(QChart::NoAnimation);

	m_AxisX = new QBarCategoryAxis();   //实例化坐标轴文字标识轴
	m_AxisX->setLabelsColor(QColor(255, 255, 255));
	m_AxisX->setTitleVisible(true);
	m_AxisX->setLabelsVisible(true);
	m_AxisX->setGridLineVisible(false);   //隐藏背景网格Y轴框线

	m_AxisY = new QValueAxis();
	m_AxisY->setLabelsColor(QColor(255, 255, 255));
	m_AxisY->setGridLineVisible(false);   //隐藏背景网格X轴框线
	m_AxisY->setLabelFormat("%d");
	m_AxisY->setTickCount(4);             // 轴上点的个数

	QBrush mBrush;
	//#1df2ff
	mBrush.setColor(QColor(29, 242, 255));
	m_BarChar->setTitleBrush(mBrush);
	m_BarChar->setTitleFont(QFont("18pt 微软雅黑"));						  //![5]
	m_BarChar->legend()->setVisible(false); //设置图例为显示状态
	m_BarChar->legend()->setAlignment(Qt::AlignBottom);//设置图例的显示位置在底部
	m_BarChar->legend()->hide();
	m_BarChar->setBackgroundVisible(false);
	m_BarChar->createDefaultAxes();//创建默认的坐标轴（笛卡尔坐标），一定要有这一句

	ui.graphicsView_Chart->setChart(m_BarChar);

	m_BarChar->setAxisX(m_AxisX);
	m_BarChar->setAxisY(m_AxisY);
}

void TeamUI::refreshChart(QList<BarSetInfo> lstSeries)
{
	m_AxisX->clear();
	m_BarChar->removeAllSeries();
	float fMaxX = 0;
	double SumWeight = 0;
	for (const auto & info : lstSeries)
	{
		QBarSeries  * pSeries = new QBarSeries();
		pSeries->setLabelsPosition(QAbstractBarSeries::LabelsInsideBase);
		pSeries->setLabelsVisible(true);
		pSeries->setName(info.strBarsetName);
		m_AxisX->append(info.strBarsetName);

		QBarSet * pBarSet = new QBarSet(info.strBarsetName);
		*pBarSet << info.fBarVolume;
		pSeries->append(pBarSet);

		if (info.fBarVolume > fMaxX)
			fMaxX = info.fBarVolume;

		m_BarChar->addSeries(pSeries);
		m_BarChar->setAxisX(m_AxisX, pSeries);
	}
	m_AxisY->setRange(0, fMaxX + 2);
	m_BarChar->setTitle("成员完成任务情况");
}

void TeamUI::refershTable(const QList<TaskInfo> & listInfo)
{
	int nRow = ui.tw_Task->rowCount();
	for (int i = 0; i < listInfo.size(); i++)
	{
		const TaskInfo & info = listInfo[i];
		if (i >= nRow)
		{
			ui.tw_Task->insertRow(i);

			//任务执行人
			QTableWidgetItem * pItem = new QTableWidgetItem();
			pItem->setText(m_mapUserInfo[info.strUserExec].strUserName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 0, pItem);

			//项目名称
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

			//任务创建人
			pItem = new QTableWidgetItem();
			pItem->setText(m_mapUserInfo[info.strUserCreate].strUserName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 8, pItem);

			//任务优先级
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.nTaskPriority));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 9, pItem);

			//任务规划时长
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.fPlannedDuration));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 10, pItem);

			//任务实际使用
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.fActualDuration));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 11, pItem);

			//任务实际得分
			pItem = new QTableWidgetItem();
			pItem->setText(QString::number(info.fScore));
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_Task->setItem(i, 12, pItem);
		}
		else
		{
			//任务执行人
			QTableWidgetItem * pItem = ui.tw_Task->item(i, 0);
			pItem->setText(m_mapUserInfo[info.strUserExec].strUserName);

			//项目名称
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

			//任务创建人
			pItem = ui.tw_Task->item(i, 8);
			pItem->setText(m_mapUserInfo[info.strUserCreate].strUserName);

			//任务优先级
			pItem = ui.tw_Task->item(i, 9);
			pItem->setText(QString::number(info.nTaskPriority));

			//任务规划时长
			pItem = ui.tw_Task->item(i, 10);
			pItem->setText(QString::number(info.fPlannedDuration));

			//任务实际使用
			pItem = ui.tw_Task->item(i, 11);
			pItem->setText(QString::number(info.fActualDuration));

			//任务实际得分
			pItem = ui.tw_Task->item(i, 12);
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

//接收TCP数据
void TeamUI::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);
	if (_CmdID == Request_TeamInfoQuery)
	{
		//当前用户所在的团队信息
		RequestCmd_TeamInfoQuery RequestCmd;
		RequestCmd.getDataFromJson(strVal);

		if (RequestCmd.listInfo.size() > 0)
			m_TeamInfo = RequestCmd.listInfo.first();

		if (m_TeamInfo.nTeamID > 0)
		{
			//进入团队信息界面
			ui.widget_top->show();
			on_btn_TeamMemberList_clicked();

			//获取当前团队下的成员用户信息
			loadTeamUserData();

			QEventLoop loop;
			QTimer::singleShot(200, &loop, &QEventLoop::quit);
			loop.exec();

			//加载当前团队的成员列表信息
			loadTeamMemberData();
		}
	}
	else if (_CmdID == Request_UserQueryTeam)
	{
		//用户所在团队的用户信息
		RequestCmd_UserQueryTeam RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		if (RequestCmd.listUserInfo.size() > 0)
		{
			ShareData::getInstance()->setUserInfo(RequestCmd.listUserInfo);
			disconnect(ui.cbx_TeamMember, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TeamUI::slotQueryData);
			QString strCurrentUser = ui.cbx_TeamMember->currentData().toString();
			int nCurrentIndex = 0;
			ui.cbx_TeamMember->clear();
			int nCount = 0;
			ui.cbx_TeamMember->addItem("全部", 0);
			for (const UserInfo & info : m_mapUserInfo)
			{
				ui.cbx_TeamMember->addItem(info.strUserName, info.strUserID);
				if (info.strUserID == strCurrentUser)
					nCurrentIndex = nCount;
				nCount++;
			}
			ui.cbx_TeamMember->setCurrentIndex(nCurrentIndex);
			connect(ui.cbx_TeamMember, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TeamUI::slotQueryData);
		}
	}
	else if (_CmdID == Request_TeamMemberQuery)
	{
		//用户所在团队的用户信息
		RequestCmd_TeamMemberQuery RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		m_mapTeamMember.clear();
		for (const auto & info : RequestCmd.listInfo)
			m_mapTeamMember[info.strUserID] = info;
		refreshTeamMemberUI();
	}
	else if (_CmdID == Request_TaskQuery)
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

		QMap<int, QString> mapStatusName;
		mapStatusName[Task_UnKnow] = "未知";
		mapStatusName[Task_WaitStart] = "待进行";
		mapStatusName[Task_Runing] = "进行中";
		mapStatusName[Task_TimeOut] = "已超时";
		mapStatusName[Task_Completion] = "已完成";
		mapStatusName[Task_Pause] = "暂停中";
		mapStatusName[Task_Abandonment] = "已废弃";

		if (ui.sw_Chart->currentIndex() == 1)
		{
			QMap<int, BarSetInfo> _mapInfo;
			for (TaskInfo & _info : RequestInfo.listTask)
			{
				_mapInfo[_info.nTaskStatus].strBarsetName = mapStatusName[_info.nTaskStatus];
				_mapInfo[_info.nTaskStatus].fBarVolume += 1;
			}
			QList<BarSetInfo> listInfo = _mapInfo.values();
			refreshChart(listInfo);
		}
		else
		{
			refershTable(RequestInfo.listTask);
		}
	}
}

void TeamUI::slotQueryData()
{
	RequestCmd_TaskQuery info;
	//项目ID
	if (ui.cbx_Project->currentIndex() > -1)
		info.strProjectName = ui.cbx_Project->currentText();
	//用户ID
	if (ui.cbx_TeamMember->currentIndex() > 0)
		info.strUserID = ui.cbx_TeamMember->currentData().toInt();
	//筛选条件-任务状态
	if (ui.rb_All->isChecked())
		info.Conditions_Status = Task_UnKnow;
	else if (ui.rb_Done->isChecked())
		info.Conditions_Status = Task_Completion;
	else if (ui.rb_Undone->isChecked())
		info.Conditions_Status = Task_Runing;

	// 筛选条件-时间
	if (!ui.rb_Custom->isChecked())
	{
		info.Conditions_DateStart = ui.dt_Start->dateTime().toTime_t();
		info.Conditions_DateEnd = ui.dt_End->dateTime().toTime_t();
	}
	//筛选条件-第几页
	info.Conditions_Page = m_iCurrentPage;
	//筛选条件-一页几行
	info.Conditions_PageRow = m_iPageRow;

	QString strCmd = info.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

void TeamUI::on_le_Row_editingFinished()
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

void TeamUI::on_btn_FirstPage_clicked()
{
	m_iCurrentPage = 1;
	ui.le_Jump->setText(QString::number(m_iCurrentPage));
	slotQueryData();
}

void TeamUI::on_btn_upPage_clicked()
{
	if (m_iCurrentPage > 1)
	{
		m_iCurrentPage--;
		ui.le_Jump->setText(QString::number(m_iCurrentPage));
		slotQueryData();
	}
}

void TeamUI::on_btn_NextPage_clicked()
{
	if (m_iCurrentPage < m_iAllPage)
	{
		m_iCurrentPage++;
		ui.le_Jump->setText(QString::number(m_iCurrentPage));
		slotQueryData();
	}
}

void TeamUI::on_btn_Jump_clicked()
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

void TeamUI::on_btn_LastPage_clicked()
{
	m_iCurrentPage = m_iAllPage;
	ui.le_Jump->setText(QString::number(m_iCurrentPage));
	slotQueryData();
}

//团队成员界面
void TeamUI::on_btn_TeamMemberList_clicked()
{
	ui.stackedWidget->setCurrentIndex(1);
	ui.btn_TeamMemberList->setEnabled(false);
	ui.btn_TaskList->setEnabled(true);
	//ui.btn_TaskStatistic->setEnabled(true);
	//ui.btn_TeamMenberScore->setEnabled(true);
}

//任务查看界面
void TeamUI::on_btn_TaskList_clicked()
{
	ui.stackedWidget->setCurrentIndex(2);
	ui.btn_TeamMemberList->setEnabled(true);
	ui.btn_TaskList->setEnabled(false);
	//ui.btn_TaskStatistic->setEnabled(true);
	//ui.btn_TeamMenberScore->setEnabled(true);
}

////任务统计界面
//void TeamUI::on_btn_TaskStatistic_clicked()
//{
//	ui.stackedWidget->setCurrentIndex(3);
//	ui.btn_TeamMemberList->setEnabled(true);
//	ui.btn_TaskList->setEnabled(true);
//	ui.btn_TaskStatistic->setEnabled(false);
//	ui.btn_TeamMenberScore->setEnabled(true);
//}
//
////任务评分界面
//void TeamUI::on_btn_TeamMenberScore_clicked()
//{
//	ui.stackedWidget->setCurrentIndex(4);
//	ui.btn_TeamMemberList->setEnabled(true);
//	ui.btn_TaskList->setEnabled(true);
//	ui.btn_TaskStatistic->setEnabled(true);
//	ui.btn_TeamMenberScore->setEnabled(false);
//}

//新建团队
void TeamUI::on_btn_CreateTeam_clicked()
{
	m_pTeamEdit->exec();
}

//退出团队
void TeamUI::on_btn_QuitTeam_clicked()
{
	if (QMessageBox::Ok == Messagebox::information("提示", QString("是否退出团队“%1”？").arg(m_TeamInfo.strTeamName),false))
	{
		RequestCmd_TeamMemberOperation RequestCmd;
		RequestCmd.nOperationTypeType = Operation_Delete;
		RequestCmd.sTeamMemberInfo.nAutoID = m_TeamInfo.nTeamID;
	}
}

//新建团队成员
void TeamUI::on_btn_AddTeamMember_clicked()
{
	m_pTeamMemberAdd->setTeamInfo(m_TeamInfo);
	m_pTeamMemberAdd->exec();
}

//加载当前用户所在的团队信息
void TeamUI::slotloadTeanData()
{
	RequestCmd_TeamInfoQuery RequestCmd;
	RequestCmd.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	
	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

void TeamUI::on_btn_Statistics_clicked()
{
	if (ui.sw_Chart->currentIndex() == 0)
	{
		ui.btn_Statistics->setText("表格");
		ui.sw_Chart->setCurrentIndex(1);
	}
	else
	{
		ui.btn_Statistics->setText("统计");
		ui.sw_Chart->setCurrentIndex(0);
	}
}

//加载当前团队的成员信息
void TeamUI::loadTeamMemberData()
{
	RequestCmd_TeamMemberQuery RequestCmd;
	RequestCmd.nTeamID = m_TeamInfo.nTeamID;

	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//加载当前团队的成员用户信息
void TeamUI::loadTeamUserData()
{
	RequestCmd_UserQueryTeam RequestCmd;
	RequestCmd.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;

	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//刷新团队用户信息表格
void TeamUI::refreshTeamMemberUI()
{
	QMap<QString, UserInfo> _mapUserInfo;
	ShareData::getInstance()->getUserInfo(_mapUserInfo);

	int nRow = 0;
	for (const auto & info : m_mapTeamMember)
	{
		//listHeader << "用户账号" << "用户名称" << "职位" << "参与项目数" << "当前任务数" << "超时任务数";
		if (nRow < ui.tw_TeamMember->rowCount())
		{
			//用户账号
			ui.tw_TeamMember->item(nRow, 0)->setText(info.strUserID);
			//用户名称
			ui.tw_TeamMember->item(nRow, 1)->setText(_mapUserInfo[info.strUserID].strUserName);
			//职位
			QString strPosition = "普通成员";
			if (info.nProjectPosition == 1)
				strPosition = "管理员";
			ui.tw_TeamMember->item(nRow, 2)->setText(strPosition);
			//参与项目数
			ui.tw_TeamMember->item(nRow, 3)->setText("0");
			//当前任务数
			ui.tw_TeamMember->item(nRow, 4)->setText("0");
			//超时任务数
			ui.tw_TeamMember->item(nRow, 5)->setText("0");
		}
		else
		{
			ui.tw_TeamMember->insertRow(nRow);
			//用户账号
			QTableWidgetItem * pItem = new QTableWidgetItem();
			pItem->setText(info.strUserID);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_TeamMember->setItem(nRow, 0, pItem);
			//用户名称
			pItem = new QTableWidgetItem();
			pItem->setText(_mapUserInfo[info.strUserID].strUserName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_TeamMember->setItem(nRow, 1, pItem);

			//职位
			QString strPosition = "普通成员";
			if (info.nProjectPosition == 1)
				strPosition = "管理员";
			pItem = new QTableWidgetItem();
			pItem->setText(strPosition);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_TeamMember->setItem(nRow, 2, pItem);

			//参与项目数
			pItem = new QTableWidgetItem();
			pItem->setText("0");
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_TeamMember->setItem(nRow, 3, pItem);
			//当前任务数
			pItem = new QTableWidgetItem();
			pItem->setText("0");
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_TeamMember->setItem(nRow, 4, pItem);
			//超时任务数
			pItem = new QTableWidgetItem();
			pItem->setText("0");
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_TeamMember->setItem(nRow, 5, pItem);
		}
		nRow++;
	}

	while (ui.tw_TeamMember->rowCount() > nRow + 1)
		ui.tw_TeamMember->removeRow(nRow + 1);
}
