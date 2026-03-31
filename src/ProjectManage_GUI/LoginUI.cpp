#include <QMessageBox>

#include "LoginUI.h"
#include "WnTcpClient.h"
#include "Messagebox.h"

LoginUI::LoginUI(QWidget *parent)
	: DialogBase(parent, false, true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	initUI();
	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
}

LoginUI::~LoginUI()
{
}

void LoginUI::on_btn_Login_clicked()
{
	QString strUserID = ui.Le_UserID->text();
	QString strPwd = ui.le_UserPwd->text();
	if (strUserID.isEmpty() || strPwd.isEmpty())
	{
		ui.lb_LoginMsg->setText("请输入账号/密码!");
		return;
	}
	RequestCmd_UserLogin info;
	info.sLoginUser.strUserID = strUserID;
	info.sLoginUser.strPwd = strPwd;
	QString strCmd = info.getCmdFromData();
	int nWrite = WnTcpClient::getInstance()->sendTcpAsync(strCmd);
	if (nWrite > 0)
	{
		m_nWaitRecv = true;
		QTimer::singleShot(WaitTime, this, [=] {
			if (m_nWaitRecv)
				slotOnTcpRecv("");
		});
	}
	else
	{
		ui.lb_LoginMsg->setText("网络异常,发送失败!");
	}
}

void LoginUI::on_btn_Close_clicked()
{
	this->reject();
}

void LoginUI::slotOnTcpRecv(QString strVal)
{
	m_nWaitRecv = false;
	if (strVal.isEmpty())
	{
		ui.lb_LoginMsg->setText("服务器返回错误，请稍后再试!");
		return;
	}

	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);
	if (_CmdID == Request_UserLogin)
	{
		RequestCmd_UserLogin _UserInfo;
		if (!_UserInfo.getDataFromJson(strVal))
		{
			ui.lb_LoginMsg->setText("服务器返回错误，请稍后再试!");
			return;
		}
		if (_UserInfo.nValidationStatus == UserLoginValidation::ValidationSuccessful)
		{
			g_ConfigInfo.sUserLogininfo.strUserID = _UserInfo.sLoginUser.strUserID;						//用户ID
			g_ConfigInfo.sUserLogininfo.strUserName = _UserInfo.sLoginUser.strUserName;					//用户名称
			g_ConfigInfo.sUserLogininfo.nUserPermission = _UserInfo.sLoginUser.nUserPermission;			//用户权限
			g_ConfigInfo.sUserLogininfo.nUserGender = _UserInfo.sLoginUser.nUserGender;					//用户性别
			g_ConfigInfo.sUserLogininfo.strUserPhoneNumber = _UserInfo.sLoginUser.strUserPhoneNumber;	//用户电话号码
			g_ConfigInfo.sUserLogininfo.dtLoginTime = QDateTime::currentDateTime();						//登录时间
			g_ConfigInfo.sUserLogininfo.dtLogoutTime = QDateTime::currentDateTime();					//登出时间
			this->accept();
		}
		else
		{
			ui.lb_LoginMsg->setText("账号/密码错误!");
		}
	}
	else if (_CmdID == Request_UserInfoOperator)
	{
		RequestCmd_UserInfoOperator RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		if (RequestCmd.nRet == 1)
		{
			Messagebox::information("提示", "注册成功！");
			on_btn_Back_clicked();
			ui.Le_UserID->setText(RequestCmd.sUserInfo.strUserID);
		}
		else 
		{
			if (RequestCmd.nRet == 1062 )
				Messagebox::information("提示", "注册失败!该账号已存在！");
			else
				Messagebox::information("提示", "注册失败!原因:" + RequestCmd.strError);
		}
	}
}

//注册用户
void LoginUI::on_btn_RegisterSave_clicked()
{
	ui.lb_RegisterUserID->hide();
	ui.lb_RegisterUserPwd->hide();
	ui.lb_RegisterUserPwd2->setText("请输入!");
	ui.lb_RegisterUserPwd2->hide();
	ui.lb_RegisterUserName->hide();

	RequestCmd_UserInfoOperator RequestCmd;
	RequestCmd.nOperationTypeType = Operation_Insert;
	RequestCmd.sUserInfo.strUserID = ui.Le_RegisterUserID->text();										//用户ID
	RequestCmd.sUserInfo.strPwd = ui.Le_RegisterUserPwd->text();										//用户密码
	RequestCmd.sUserInfo.strUserName = ui.Le_RegisterName->text();										//用户名称
	RequestCmd.sUserInfo.nUserPermission = UserPermission::User_Normal;									//用户权限
	RequestCmd.sUserInfo.nUserGender = (UserGender)ui.cbx_RegisterGender->currentData().toInt();		//用户性别
	RequestCmd.sUserInfo.strUserPhoneNumber = ui.le_RegisterPhone->text();								//用户电话号码
	RequestCmd.sUserInfo.dtLoginTime = QDateTime::currentDateTime();									//登录时间

	if (RequestCmd.sUserInfo.strUserID.isEmpty())
	{
		ui.lb_RegisterUserID->show();
		ui.Le_RegisterUserID->setFocus();
		return;
	}
	if (RequestCmd.sUserInfo.strPwd.isEmpty())
	{
		ui.lb_RegisterUserPwd->show();
		ui.Le_RegisterUserPwd->setFocus();
		return;
	}
	QString strPwd2 = ui.Le_RegisterUserPwd2->text();
	if (strPwd2.isEmpty())
	{
		ui.lb_RegisterUserPwd2->show();
		ui.Le_RegisterUserPwd2->setFocus();
		return;
	}
	if (strPwd2 != RequestCmd.sUserInfo.strPwd)
	{
		ui.lb_RegisterUserPwd2->setText("两次密码不一致!");
		ui.lb_RegisterUserPwd2->show();
	}
	if (RequestCmd.sUserInfo.strUserName.isEmpty())
	{
		ui.lb_RegisterUserName->show();
		ui.Le_RegisterName->setFocus();
		return;
	}

	ui.lb_RegisterUserID->hide();
	ui.lb_RegisterUserPwd->hide();
	ui.lb_RegisterUserPwd2->hide();
	ui.lb_RegisterUserName->hide();

	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//转到注册界面
void LoginUI::on_btn_Register_clicked()
{
	ui.stackedWidget->setCurrentIndex(1);
	ui.lb_RegisterUserID->hide();
	ui.lb_RegisterUserPwd->hide();
	ui.lb_RegisterUserName->hide();

	ui.Le_RegisterUserID->clear();
	ui.Le_RegisterUserPwd->clear();
	ui.Le_RegisterName->clear();
	ui.le_RegisterPhone->clear();
}

//返回到登录界面
void LoginUI::on_btn_Back_clicked()
{
	ui.stackedWidget->setCurrentIndex(0);
	ui.lb_LoginMsg->setText("");
}

void LoginUI::initUI()
{
	ui.lb_LoginMsg->setText("");
	ui.Le_UserID->clear();
	ui.le_UserPwd->clear();
	ui.Le_UserID->setFocus();
	ui.le_UserPwd->setEchoMode(QLineEdit::Password);

	ui.Le_RegisterUserID->clear();
	ui.Le_RegisterUserPwd->clear();
	ui.Le_RegisterUserPwd2->clear();
	ui.Le_RegisterName->clear();
	ui.le_RegisterPhone->clear();

	ui.cbx_RegisterGender->clear();
	QList<UserGender> listKey = s_mapDescription_UserGender.keys();
	for (UserGender _gender : listKey)
		ui.cbx_RegisterGender->addItem(s_mapDescription_UserGender[_gender],_gender);
	ui.cbx_RegisterGender->setCurrentIndex(0);
	ui.le_RegisterPhone->clear();

	ui.lb_RegisterUserID->hide();
	ui.lb_RegisterUserPwd->hide();
	ui.lb_RegisterUserPwd2->hide();
	ui.lb_RegisterUserName->hide();

	ui.stackedWidget->setCurrentIndex(0);
}

void LoginUI::showEvent(QShowEvent * event)
{
	ui.lb_LoginMsg->setText("");
	ui.Le_UserID->clear();
	ui.le_UserPwd->clear();

//#ifdef _DEBUG
//	ui.Le_UserID->setText("ll");
//	ui.le_UserPwd->setText("ll123");
//#endif // _DEBUG

	ui.lb_RegisterUserID->hide();
	ui.lb_RegisterUserPwd->hide();
	ui.lb_RegisterUserName->hide();

	return DialogBase::showEvent(event);
}

void LoginUI::keyPressEvent(QKeyEvent * event)
{
	if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
	{
		if (ui.stackedWidget->currentIndex() == 0)
			on_btn_Login_clicked();
		else if (ui.stackedWidget->currentIndex() == 1)
			on_btn_RegisterSave_clicked();
	}
}
