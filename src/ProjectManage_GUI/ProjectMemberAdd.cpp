#include "ProjectMemberAdd.h"
#include "ShareData.h"
#include "WnTcpClient.h"

ProjectMemberAdd::ProjectMemberAdd(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	connect(ui.le_TeamMember, &QLineEdit::textChanged, this, &ProjectMemberAdd::slotOnTeamMemberTextChange);
	connect(ui.le_ProjectMember, &QLineEdit::textChanged, this, &ProjectMemberAdd::slotOnProjectMemberTextChange);
	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
}

ProjectMemberAdd::~ProjectMemberAdd()
{
}

//初始化界面
void ProjectMemberAdd::initUI()
{
	ui.lb_Title->clear();
	ui.le_TeamMember->clear();
	ui.le_ProjectMember->clear();

	while (ui.tw_TeamMenber->rowCount())
		ui.tw_TeamMenber->removeRow(0);
	while (ui.tw_ProjectMenber->rowCount())
		ui.tw_ProjectMenber->removeRow(0);

	ui.tw_TeamMenber->setColumnCount(1);
	ui.tw_ProjectMenber->setColumnCount(1);

	connect(ui.tw_TeamMenber, &QTableWidget::itemDoubleClicked, this, &ProjectMemberAdd::slotTeamMemberTableDoubleClicked);
	connect(ui.tw_ProjectMenber, &QTableWidget::itemDoubleClicked, this, &ProjectMemberAdd::slotProjectMenberTableDelDoubleClicked);
}

void ProjectMemberAdd::setProjectInfo(const ProjectInfo & info)
{
	m_CurrentProject = info;
	ui.lb_Title->setText(m_CurrentProject.strProjectName);
}

//接收TCP数据
void ProjectMemberAdd::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);
	if (_CmdID == Request_TeamInfoQuery)
	{
		//当前用户所在的团队信息
		RequestCmd_TeamInfoQuery RequestCmd;
		RequestCmd.getDataFromJson(strVal);

		TeamInfo _sTeamInfo;
		if (RequestCmd.listInfo.size() > 0)
			_sTeamInfo = RequestCmd.listInfo.first();

		if (_sTeamInfo.nTeamID > 0)
		{
			//获取团队成员
			RequestCmd_TeamMemberQuery RequestCmd;
			RequestCmd.nTeamID = _sTeamInfo.nTeamID;
			QString strCmd = RequestCmd.getCmdFromData();
			WnTcpClient::getInstance()->sendTcpAsync(strCmd);
		}
	}
	else if (_CmdID == Request_ProjectMemberQuery)
	{
		//用户所在团队的用户信息
		RequestCmd_ProjectMemberQuery RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		m_mapProjectMember.clear();
		for (const auto & info : RequestCmd.listInfo)
			m_mapProjectMember[info.strUserID] = info;
		refreshPrijectMemberTableUI();
	}
	else if (_CmdID == Request_TeamMemberQuery)
	{
		//用户所在团队的用户信息
		RequestCmd_TeamMemberQuery RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		m_mapTeamMemberInfo.clear();
		for (const auto & info : RequestCmd.listInfo)
			m_mapTeamMemberInfo[info.strUserID] = info;
		refreshTeamMemberTableUI();
	}
}

//团队成员匹配文本改变
void ProjectMemberAdd::slotOnTeamMemberTextChange(const QString & strText)
{
	QList<QTableWidgetItem *> _listItem = ui.tw_TeamMenber->findItems(strText, Qt::MatchContains);
	int nRow = ui.tw_TeamMenber->rowCount();
	for (int i = 0; i < nRow; i++)
	{
		QTableWidgetItem * _Item = ui.tw_TeamMenber->item(i, 0);
		ui.tw_TeamMenber->setRowHidden(i, !_listItem.contains(_Item));
	}
}

//项目成员匹配文本改变
void ProjectMemberAdd::slotOnProjectMemberTextChange(const QString & strText)
{
	QList<QTableWidgetItem *> _listItem = ui.tw_ProjectMenber->findItems(strText, Qt::MatchContains);
	int nRow = ui.tw_ProjectMenber->rowCount();
	for (int i = 0; i < nRow; i++)
	{
		QTableWidgetItem * _Item = ui.tw_ProjectMenber->item(i, 0);
		ui.tw_ProjectMenber->setRowHidden(i, !_listItem.contains(_Item));
	}
}

//团队成员表格双击
void ProjectMemberAdd::slotTeamMemberTableDoubleClicked(QTableWidgetItem *item)
{
	QString strUserID = item->data(Qt::UserRole).toString();
	if (strUserID.isEmpty()) return;

	//添加成员到项目
}

//项目成员表格双击
void ProjectMemberAdd::slotProjectMenberTableDelDoubleClicked(QTableWidgetItem *item)
{
	QString strUserID = item->data(Qt::UserRole).toString();
	if (strUserID.isEmpty()) return;

	//移除成员

}

//获取团队成员信息和项目成员信息
void ProjectMemberAdd::slotGetTeamAndProjectMember()
{
	//获取当前用户所在的的团队
	RequestCmd_TeamInfoQuery RequestTeamCmd;
	RequestTeamCmd.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	QString strCmd = RequestTeamCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);

	//获取当前项目的成员信息
	RequestCmd_ProjectMemberQuery RequestPojectCmd;
	RequestPojectCmd.strProjectName = m_CurrentProject.strProjectName;
	strCmd = RequestTeamCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//关闭按钮
void ProjectMemberAdd::on_btn_Close_clicked()
{
	this->reject();
}

//刷新团队成员成员的表格信息
void ProjectMemberAdd::refreshTeamMemberTableUI()
{
	//获取用户信息
	QMap<QString, UserInfo> _mapUserInfo;
	ShareData::getInstance()->getUserInfo(_mapUserInfo);

	//更新团队成员表格
	while (ui.tw_TeamMenber->rowCount())
		ui.tw_TeamMenber->removeRow(0);
	int nRow = 0;
	for (const auto & info : m_mapTeamMemberInfo)
	{
		if (m_mapProjectMember.contains(info.strUserID)) continue;
		ui.tw_TeamMenber->insertRow(nRow);
		QTableWidgetItem * pItem = new QTableWidgetItem();
		QString strText;
		const UserInfo _userInfo = _mapUserInfo[info.strUserID];
		if (_userInfo.strUserPhoneNumber.isEmpty())
			strText = QString("%1(%2)").arg(_userInfo.strUserName).arg(_userInfo.strUserID);
		else
			strText = QString("%1(%2)").arg(_userInfo.strUserName).arg(_userInfo.strUserPhoneNumber);
		pItem->setText(strText);
		pItem->setData(Qt::UserRole, _userInfo.strUserID);
		pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
		ui.tw_TeamMenber->setItem(nRow, 0, pItem);
		nRow++;
	}
}

//刷新项目成员的表格信息
void ProjectMemberAdd::refreshPrijectMemberTableUI()
{
	//获取用户信息
	QMap<QString, UserInfo> _mapUserInfo;
	ShareData::getInstance()->getUserInfo(_mapUserInfo);

	//更新项目成员表格
	while (ui.tw_ProjectMenber->rowCount())
		ui.tw_ProjectMenber->removeRow(0);
	int nRow = 0;
	for (const auto & info : m_mapProjectMember)
	{
		if (m_mapProjectMember.contains(info.strUserID)) continue;
		ui.tw_ProjectMenber->insertRow(nRow);
		QTableWidgetItem * pItem = new QTableWidgetItem();
		QString strText;
		const UserInfo _userInfo = _mapUserInfo[info.strUserID];
		if (_userInfo.strUserPhoneNumber.isEmpty())
			strText = QString("%1(%2)").arg(_userInfo.strUserName).arg(_userInfo.strUserID);
		else
			strText = QString("%1(%2)").arg(_userInfo.strUserName).arg(_userInfo.strUserPhoneNumber);
		pItem->setText(strText);
		pItem->setData(Qt::UserRole, _userInfo.strUserID);
		pItem->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
		ui.tw_ProjectMenber->setItem(nRow, 0, pItem);
		nRow++;
	}
}