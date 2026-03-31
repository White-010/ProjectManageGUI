#include <QFile>
#include <QTimer>

#include "MainWindow.h"
#include "WnTcpClient.h"
#include "ShareHeader.h"
#include "ShareData.h"

#include "LoginUI.h"
#include "IndexUI.h"
#include "SystemSetUI.h"
#include "PersionUI.h"
#include "TeamUI.h"
#include "ProjectListUI.h"
#include "NoteUI.h"
#include "Messagebox.h"

MainWindow::MainWindow(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint)
{
    ui.setupUi(this);

	//读取配置文件
	LoadConfig();

	WnTcpClient::getInstance()->setServerAddres(g_ConfigInfo.strServerIP,g_ConfigInfo.nServerPort);
	connect(WnTcpClient::getInstance(), &WnTcpClient::sendRecvData, this, &MainWindow::slotOnTcpRecv);

	//主页
	m_pIndexUI = new IndexUI;
	ui.stackedMain->addWidget(m_pIndexUI);
	connect(m_pIndexUI, &IndexUI::sendGetBaseDataSuc, this, &MainWindow::slotInit);

	//系统
	m_pSystemUI = new SystemSetUI;
	connect(m_pSystemUI,&SystemSetUI::sendQuitUser,this,&MainWindow::slotOnQuitUser);
	ui.stackedMain->addWidget(m_pSystemUI);

	//个人
	m_pPersion = new PersionUI;
	ui.stackedMain->addWidget(m_pPersion);

	//团队
	m_pTeamUI = new TeamUI;
	ui.stackedMain->addWidget(m_pTeamUI);

	//项目
	m_pProject = new ProjectListUI;
	ui.stackedMain->addWidget(m_pProject);

	//笔记
	m_pNoteUI = new NoteUI;
	ui.stackedMain->addWidget(m_pNoteUI);

	QTimer::singleShot(500, this, &MainWindow::slotCheckLogin);

	//==========主页
	//日期、目前进行中的任务、我参与的项目、最近联系的5位好友,最新笔记
	//等于各个功能都显示一部分
	//消息提示列表

	//==========个人任务管理
	//任务列表（所以任务、未完成任务、已完成任务、已逾期任务、项目组分类、新建任务）、图表显示（柱形、圆形、折线（完成量/任务量））
	//周分配任务、个人任务
	//新建任务（项目->需项目负责人审批）（个人的直接添加）

	//==========项目任务管理（分个人界面和管理界面）
	//项目列表=====-> 
	//个人界面-->
	//			·项目内个人任务（当前任务、所有任务、已完成任务、未完成任务、分时间段查询)、图表显示（柱形、圆形、折线（完成量/任务量））
	//			·新建项目任务：项目、标题、内容、创建人、执行人、开始时间、结束时间、计划工时 | 完成评分（工时评分）（项目->需项目负责人审批）
	//管理员界面-->（项目负责人）:
	//			·新建任务：项目、标题、内容、创建人、执行人、开始时间、结束时间、计划工时 | 完成评分（工时评分）
	//团队管理界面 ->总负责人，身份
	//			·本项目组全部任务（当前任务、所有任务、已完成任务、未完成任务)、图表显示（柱形、圆形、折线（完成量/任务量））
	//			·本项目新建项目任务：标题、内容、创建人、执行人、开始时间、结束时间、计划工时 | 完成评分（工时评分）
	//			·新增项目组成员（名称搜索/手机号搜索）
	//项目的增删改查--> （删除并不直接删除）
	//交互备注-->
	//			·新增任务后，数据给到后台，后台并给出提示到对应用户（个人添加则不需要提示），个人用户点击后刷新对应信息
	//			·任务完成/新增备注后，后台给出到对应提示
	//			·任务有备注更新后,但是未完成，在该任务条目上给出提示

	//==========好友
	//			·好友列表（默认头像）、基本信息、右键删除&删除聊天记录
	//			·添加好友功能界面
	//			·好友的聊天窗口（长连接，心跳）（仿微信）
	
	//==========笔记/备忘录
	//			·笔记列表（时间排序、查询）,导出成txt,word
	//			·点击列表，查看具体内容
	//			·新增笔记（标题、内容）

	//==========管理界面
	//			·用户管理界面（增删改查）
	//			·项目列表管理界面（增删改查） --> 
	//											·项目内的所有任务查、删
	//											·项目组成员查、删
}

void MainWindow::hideEvent(QHideEvent *event)
{

}

void MainWindow::on_btn_Index_clicked()
{
	ui.btn_Index->setChecked(true);
	ui.btn_SystemSet->setChecked(false);
	ui.btn_Persion->setChecked(false);
	ui.btn_Team->setChecked(false);
	ui.btn_Project->setChecked(false);
	ui.btn_Note->setChecked(false);

	ui.stackedMain->setCurrentWidget(m_pIndexUI);
}

void MainWindow::on_btn_SystemSet_clicked()
{
	ui.btn_Index->setChecked(false);
	ui.btn_SystemSet->setChecked(true);
	ui.btn_Persion->setChecked(false);
	ui.btn_Team->setChecked(false);
	ui.btn_Project->setChecked(false);
	ui.btn_Note->setChecked(false);

	ui.stackedMain->setCurrentWidget(m_pSystemUI);
}

void MainWindow::on_btn_Persion_clicked()
{
	ui.btn_Index->setChecked(false);
	ui.btn_SystemSet->setChecked(false);
	ui.btn_Persion->setChecked(true);
	ui.btn_Team->setChecked(false);
	ui.btn_Project->setChecked(false);
	ui.btn_Note->setChecked(false);

	ui.stackedMain->setCurrentWidget(m_pPersion);
}

void MainWindow::on_btn_Team_clicked()
{
	ui.btn_Index->setChecked(false);
	ui.btn_SystemSet->setChecked(false);
	ui.btn_Persion->setChecked(false);
	ui.btn_Team->setChecked(true);
	ui.btn_Project->setChecked(false);
	ui.btn_Note->setChecked(false);

	ui.stackedMain->setCurrentWidget(m_pTeamUI);
}

void MainWindow::on_btn_Project_clicked()
{
	ui.btn_Index->setChecked(false);
	ui.btn_SystemSet->setChecked(false);
	ui.btn_Persion->setChecked(false);
	ui.btn_Team->setChecked(false);
	ui.btn_Project->setChecked(true);
	ui.btn_Note->setChecked(false);

	ui.stackedMain->setCurrentWidget(m_pProject);
}

void MainWindow::on_btn_Note_clicked()
{
	ui.btn_Index->setChecked(false);
	ui.btn_SystemSet->setChecked(false);
	ui.btn_Persion->setChecked(false);
	ui.btn_Team->setChecked(false);
	ui.btn_Project->setChecked(false);
	ui.btn_Note->setChecked(true);

	ui.stackedMain->setCurrentWidget(m_pNoteUI);
}

void MainWindow::slotCheckLogin()
{
	if (g_ConfigInfo.sUserLogininfo.strUserID.isEmpty())
	{
		this->hide();
		LoginUI _LoginUi;
		if (_LoginUi.exec() != QDialog::Accepted)
		{
			qApp->exit(0);
			return;
		}
		_LoginUi.hide();
		this->show();

		getBaseData();
		on_btn_Index_clicked();
	}
}

//关闭
void MainWindow::on_btn_Close_clicked()
{
	if (QMessageBox::Ok == Messagebox::information("提示","确定退出系统？",false))
	{
		qApp->exit(0);
	}
}

//最小化
void MainWindow::on_btn_Minix_clicked()
{
	this->showMinimized();
}

void MainWindow::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);

	if (_CmdID == Request_UserQueryTeam)
	{
		RequestCmd_UserQueryTeam info;
		info.getDataFromJson(strVal);
		if (info.listUserInfo.size() > 0)
			ShareData::getInstance()->setUserInfo(info.listUserInfo);
	}
	else if (_CmdID == Request_ProjectQueryUser)
	{
		RequestCmd_ProjectQueryUser info;
		info.getDataFromJson(strVal);
		if (info.listInfo.size() > 0)
			ShareData::getInstance()->setProjectInfo(info.listInfo);
	}
}

void MainWindow::slotInit()
{

}

//退出当前账号
void MainWindow::slotOnQuitUser()
{
	g_ConfigInfo.sUserLogininfo = UserLoginInfo();
	slotCheckLogin();
}

void MainWindow::LoadConfig()
{
	QString strPath = QApplication::applicationDirPath() + "/config.ini";
	//读取项目配置文件
	QFile file(strPath);
	QString strJson;
	if (!file.open(QIODevice::ReadOnly))
	{
		file.close();
		ReWriteConfig();
		return;
	}
	else
	{
		QJsonParseError parseJsonErr;
		QJsonDocument jsonDoc = QJsonDocument::fromJson(strJson.toUtf8(), &parseJsonErr);
		if (!parseJsonErr.error == QJsonParseError::NoError)
		{
			ReWriteConfig();
			return;
		}

		QJsonObject jsonObj = jsonDoc.object();
		g_ConfigInfo.strServerIP = jsonObj.value("serverip").toString();		
		g_ConfigInfo.nServerPort = jsonObj.value("serverport").toInt();			
		g_ConfigInfo.sUserLogininfo = UserLoginInfo();
	}
}

void MainWindow::ReWriteConfig()
{
	g_ConfigInfo.strServerIP = ServerIP_Default;
	g_ConfigInfo.nServerPort = SererPort_Default;
	g_ConfigInfo.sUserLogininfo = UserLoginInfo();

	QString strPath = QApplication::applicationDirPath() + "/config.ini";
	//读取项目配置文件
	QFile file(strPath);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) 
	{
		qDebug() << "无法打开文件进行写入:" << file.errorString();
		return;
	}

	QString strJson;
	QJsonObject _obj;
	_obj.insert("serverip", g_ConfigInfo.strServerIP);
	_obj.insert("serverport", g_ConfigInfo.nServerPort);
	QJsonDocument _doc;
	_doc.setObject(_obj);
	strJson = _doc.toJson();
	QTextStream out(&file);
	out << strJson;
	file.close();
}

void MainWindow::getBaseData()
{
	//获取团队用户信息
	RequestCmd_UserQueryTeam RequestUser;
	RequestUser.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	QString strCmd = RequestUser.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);

	//获取个人涉及的项目信息
	RequestCmd_ProjectQueryUser RequestProject;
	RequestProject.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	strCmd = RequestProject.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}
