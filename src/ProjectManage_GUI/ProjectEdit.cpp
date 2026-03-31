#include "ProjectEdit.h"
#include "ShareData.h"
#include "WnTcpClient.h"
#include "ShareData.h"
#include "Messagebox.h"

ProjectEdit::ProjectEdit(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
	initUI();
}

ProjectEdit::~ProjectEdit()
{
}

//初始化界面
void ProjectEdit::initUI()
{
	ui.le_ProjectName->clear();
	ui.le_ProjenctDescription->clear();
	ui.cbx_UserManage->clear();
	ui.cbx_ProjectStatus->clear();
	QList<ProjectInfoStatus> listKey = s_mapDescription_ProjectStatus.keys();
	for (ProjectInfoStatus _status : listKey)
		ui.cbx_ProjectStatus->addItem(s_mapDescription_ProjectStatus[_status], (int)_status);
}

//设置项目信息
void ProjectEdit::setProjectInfo(const ProjectInfo & info)
{
	m_CurrentProject = info;
	if (m_CurrentProject.strProjectName.isEmpty())
		ui.le_ProjectName->setEnabled(true);
	else
		ui.le_ProjectName->setEnabled(false);

	ui.le_ProjectName->setText(m_CurrentProject.strProjectName);
	ui.le_ProjenctDescription->setText(m_CurrentProject.strProjenctDescription);
	//ui.cbx_UserManage->setCurrentText(info.strManangeUser)
	ui.cbx_ProjectStatus->setCurrentText(s_mapDescription_ProjectStatus[info.nProjectStatus]);
}

//事件-界面显示
void ProjectEdit::showEvent(QShowEvent *event)
{
	ShareData::getInstance()->getUserInfo(m_mapUserInfo);

	QString strCurrentUser = ui.cbx_UserManage->currentData().toString();
	ui.cbx_UserManage->clear();
	for (const UserInfo & info : m_mapUserInfo)
		ui.cbx_UserManage->addItem(info.strUserName, info.strUserID);
	ui.cbx_UserManage->setCurrentIndex(-1);
	ui.cbx_ProjectStatus->setCurrentIndex(0);

	return DialogBase::showEvent(event);
}

//事件-界面隐藏
void ProjectEdit::hideEvent(QHideEvent *event)
{
	ui.le_ProjectName->clear();
	ui.le_ProjenctDescription->clear();
	ui.cbx_UserManage->clear();

	ui.cbx_UserManage->setCurrentIndex(-1);
	ui.cbx_ProjectStatus->setCurrentIndex(-1);
	
	return DialogBase::hideEvent(event);
}

//接收数据
void ProjectEdit::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);

	if (_CmdID == Request_ProjectOperation)
	{
		RequestCmd_ProjectOperation RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		if (RequestCmd.nRet == 1)
		{
			Messagebox::information("提示", "添加/修改成功!");
			ShareData::getInstance()->setProjectInfo(RequestCmd.sProjectInfo);
			//	保存成功后，还需要更新一下项目信息
			emit sendRefreshProject();
			this->accept();
		}
		else
		{
			if (RequestCmd.nRet == 1062)
				Messagebox::information("提示", "添加失败!该项目已存在！");
			else
				Messagebox::information("提示", "添加/修改失败!" + RequestCmd.strError);

		}
	}
}

//保存按钮
void ProjectEdit::on_btn_Save_clicked()
{
	QString strProjectName = ui.le_ProjectName->text();						//项目名称
	m_CurrentProject.strProjenctDescription = ui.le_ProjenctDescription->text();		//项目描述
	m_CurrentProject.strManangeUser = ui.cbx_UserManage->currentData().toString();		//项目负责人		-- 用户表-UserID
	m_CurrentProject.dtProjectCreateDate = QDateTime::currentDateTime();				//项目创建时间
	m_CurrentProject.nProjectStatus = ProjectInfoStatus(ui.cbx_ProjectStatus->currentData().toInt());										//项目状态			-- 0=待启动 1=进行中 2=已结束

	RequestCmd_ProjectOperation RequestCmd;
	if (m_CurrentProject.strProjectName.isEmpty())
		RequestCmd.nOperationTypeType = Operation_Insert;
	else
		RequestCmd.nOperationTypeType = Operation_Update;
	m_CurrentProject.strProjectName = strProjectName;						//项目名称
	RequestCmd.sProjectInfo = m_CurrentProject;
	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//关闭按钮
void ProjectEdit::on_btn_Close_clicked()
{
	this->reject();
}
