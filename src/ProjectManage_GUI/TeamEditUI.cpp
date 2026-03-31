#include "MessageBox.h"
#include "TeamEditUI.h"
#include "WnTcpClient.h"

TeamEditUI::TeamEditUI(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	initUI();
	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
}

TeamEditUI::~TeamEditUI()
{
}

//初始化界面
void TeamEditUI::initUI()
{
	ui.le_TeamName->clear();
	ui.lb_TeamName->hide();
	ui.le_TeamDescription->clear();
	ui.lb_TeamDescription->hide();
}

//设置团队信息
void TeamEditUI::setTeamInfo(const TeamInfo & info)
{
	m_CurrentTeamInfo = info;
	ui.le_TeamName->setText(m_CurrentTeamInfo.strTeamName);
	ui.le_TeamDescription->setText(m_CurrentTeamInfo.strTeamDescription);
}

//接收TCP数据
void TeamEditUI::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);
	if (_CmdID == Request_TeamOperation)
	{
		RequestCmd_TeamOperation RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		if (RequestCmd.nRet == 1)
		{
			Messagebox::information("提示", "添加/修改成功!");
			this->accept();
			emit sendTeamChange();
		}
		else
		{
			Messagebox::information("提示", "添加/修改失败:" + RequestCmd.strError);
		}
	}
}

//保存按钮
void TeamEditUI::on_btn_Save_clicked()
{
	ui.lb_TeamName->hide();
	ui.lb_TeamDescription->hide();

	m_CurrentTeamInfo.strTeamName = ui.le_TeamName->text();
	m_CurrentTeamInfo.strTeamDescription = ui.le_TeamDescription->text();
	if (m_CurrentTeamInfo.strTeamName.isEmpty())
	{
		ui.lb_TeamName->show();
		ui.le_TeamName->setFocus();
		return;
	}

	ui.lb_TeamName->hide();
	ui.lb_TeamDescription->hide();

	RequestCmd_TeamOperation RequestCmd;
	RequestCmd.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	RequestCmd.sTeamInfo = m_CurrentTeamInfo;
	if (m_CurrentTeamInfo.nTeamID > 0)
		RequestCmd.nOperationTypeType = Operation_Update;
	else 
		RequestCmd.nOperationTypeType = Operation_Insert;

	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//关闭
void TeamEditUI::on_btn_Close_clicked()
{
	this->reject();
}
