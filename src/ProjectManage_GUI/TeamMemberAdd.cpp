#include "Messagebox.h"
#include "TeamMemberAdd.h"
#include "WnTcpClient.h"

TeamMemberAdd::TeamMemberAdd(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	initUI();
	connect(ui.tw_UserList, &QTableWidget::itemDoubleClicked, this, &TeamMemberAdd::slotOnTableWidgetDoubleClicked);
	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
}

TeamMemberAdd::~TeamMemberAdd()
{
}

//初始化界面
void TeamMemberAdd::initUI()
{
	QStringList listHeader;
	listHeader << "用户账号" << "用户名称" << "性别" << "电话" << "团队";
	ui.tw_UserList->setColumnCount(listHeader.size());
	ui.tw_UserList->setHorizontalHeaderLabels(listHeader);

	ui.le_SearchText->clear();
	ui.cb_ExactMatch->setChecked(false);
	ui.lb_Msg->hide();
}

//设置当前团队信息
void TeamMemberAdd::setTeamInfo(const TeamInfo & info)
{
	m_TeamInfo = info;
}

//事件-界面显示
void TeamMemberAdd::showEvent(QShowEvent *event)
{
	if (m_TeamInfo.nTeamID <= 0)
	{
		Messagebox::information("提示","无当前团队信息，返回!");
		this->accept();
		return;
	}
	ui.lb_Msg->hide();
	return DialogBase::showEvent(event);
}

//重新加载表格的数据
void TeamMemberAdd::relaodTableWidgetData()
{
	int nRow = -1;
	for (const auto & info : m_mapUserAssociatedInfo)
	{
		QColor _color = Qt::black;
		if (info.sTeamInfo.nTeamID > 0)
			_color = QColor(170, 170, 170);

		nRow++;
		
		//listHeader << "用户账号" << "用户名称" << "性别" << "电话" << "团队";
		if (nRow < ui.tw_UserList->rowCount())
		{
			//用户账号
			ui.tw_UserList->item(nRow, 0)->setText(info.sUserInfo.strUserID);
			ui.tw_UserList->item(nRow, 0)->setTextColor(_color);
			//用户名称
			ui.tw_UserList->item(nRow, 1)->setText(info.sUserInfo.strUserName);
			ui.tw_UserList->item(nRow, 1)->setTextColor(_color);
			//性别
			ui.tw_UserList->item(nRow, 2)->setText(s_mapDescription_UserGender[info.sUserInfo.nUserGender]);
			ui.tw_UserList->item(nRow, 2)->setTextColor(_color);
			//电话
			ui.tw_UserList->item(nRow, 3)->setText(info.sUserInfo.strUserPhoneNumber);
			ui.tw_UserList->item(nRow, 3)->setTextColor(_color);
			//团队
			QString strTeamName = info.sTeamInfo.strTeamName;
			if (strTeamName.isEmpty())
				strTeamName = "无";
			ui.tw_UserList->item(nRow, 4)->setText(strTeamName);
			ui.tw_UserList->item(nRow, 4)->setTextColor(_color);
		}
		else
		{
			ui.tw_UserList->insertRow(nRow);
			//用户账号
			QTableWidgetItem * pItem = new QTableWidgetItem();
			pItem->setTextColor(_color);
			pItem->setText(info.sUserInfo.strUserID);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_UserList->setItem(nRow, 0, pItem);
			//用户名称
			pItem = new QTableWidgetItem();
			pItem->setTextColor(_color);
			pItem->setText(info.sUserInfo.strUserName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_UserList->setItem(nRow, 1, pItem);
			//性别
			pItem = new QTableWidgetItem();
			pItem->setTextColor(_color);
			pItem->setText(s_mapDescription_UserGender[info.sUserInfo.nUserGender]);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_UserList->setItem(nRow, 2, pItem);
			//电话
			pItem = new QTableWidgetItem();
			pItem->setTextColor(_color);
			pItem->setText(info.sUserInfo.strUserPhoneNumber);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_UserList->setItem(nRow, 3, pItem);
			//团队
			QString strTeamName = info.sTeamInfo.strTeamName;
			if (strTeamName.isEmpty())
				strTeamName = "无";
			pItem = new QTableWidgetItem();
			pItem->setTextColor(_color);
			pItem->setText(strTeamName);
			pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
			ui.tw_UserList->setItem(nRow, 4, pItem);
		}
	}

	while (ui.tw_UserList->rowCount() > nRow + 1)
		ui.tw_UserList->removeRow(nRow + 1);
}

void TeamMemberAdd::on_btn_Close_clicked()
{
	this->reject();
}

//接收tcp数据
void TeamMemberAdd::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);
	if (_CmdID == Request_UserSearch)
	{
		RequestCmd_UserSearch RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		m_mapUserAssociatedInfo.clear();
		for (const auto & info : RequestCmd.listUserAssociatedInfo)
			m_mapUserAssociatedInfo[info.sUserInfo.strUserID] = info;
		relaodTableWidgetData();
	}
	else if (_CmdID == Request_TeamMemberOperation)
	{
		RequestCmd_TeamMemberOperation RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		if (RequestCmd.nRet == 1)
		{
			Messagebox::information("提示","添加成功!");
			on_btn_Search_clicked();
			emit sendTeamMemberChange();
		}
	}
}

//查找用户
void TeamMemberAdd::on_btn_Search_clicked()
{
	RequestCmd_UserSearch RequestCmd;
	RequestCmd.strSearchText = ui.le_SearchText->text();
	if (RequestCmd.strSearchText.isEmpty())
	{
		ui.lb_Msg->show();
		return;
	}

	if (ui.cb_ExactMatch->isChecked())
		RequestCmd.nExactMatch = 1;

	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);

	ui.lb_Msg->hide();

}
//表格双击事件
void TeamMemberAdd::slotOnTableWidgetDoubleClicked(QTableWidgetItem * pItem)
{
	int nRow = ui.tw_UserList->row(pItem);
	if (nRow < 0) return;
	QString strUserID = ui.tw_UserList->item(nRow, 0)->text();
	if (!m_mapUserAssociatedInfo.contains(strUserID)) return;
	const UserAssociatedInfo & info = m_mapUserAssociatedInfo[strUserID];
	if (info.sTeamInfo.nTeamID > 0)
	{
		//Messagebox::information("提示", "该用户已加入团队，无法添加!");
		return;
	}
	if (QMessageBox::Ok == Messagebox::information("提示", QString("是否将“%1”加入团队？").arg(info.sUserInfo.strUserName),false))
	{
		RequestCmd_TeamMemberOperation RequestCmd;
		RequestCmd.nOperationTypeType = Operation_Insert;

		RequestCmd.sTeamMemberInfo.nTeamID = m_TeamInfo.nTeamID;				//团队ID
		RequestCmd.sTeamMemberInfo.strUserID = strUserID;						//用户ID
		RequestCmd.sTeamMemberInfo.nProjectPosition = 0;						//团队职别（0=普通成员 1=团队管理者）
		RequestCmd.sTeamMemberInfo.dtJoinDate = QDateTime::currentDateTime();	//加入日期

		QString strCmd = RequestCmd.getCmdFromData();
		WnTcpClient::getInstance()->sendTcpAsync(strCmd);
	}
}
