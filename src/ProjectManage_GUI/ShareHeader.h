#ifndef KSSHAREHEADER_H
#define KSSHAREHEADER_H

#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonArray>
#include <QJsonObject>

#include "ShareStruct.h"

#define _DEBUGLOG 0					//Debug 日志
#define ServerIP_Default		"127.0.0.1"		//默认服务器IP
#define SererPort_Default		7788			//默认服务器端口号

//======================================================== 结构体 ========================================================
//数据来源界面
enum DataFromUI
{
	UI_UnKnow = 0,		//未知
	UI_Perision = 1,	//个人界面
	UI_Project = 2		//项目界面
};

struct UserLoginInfo
{
	QString			strUserID;			//用户ID
	QString			strUserName;		//用户名称
	UserPermission	nUserPermission;	//用户权限
	UserGender		nUserGender;		//用户性别
	QString			strUserPhoneNumber;	//用户电话号码
	QDateTime		dtLoginTime;		//登录时间
	QDateTime		dtLogoutTime;		//登出时间

	UserLoginInfo()
	{
		nUserPermission = User_Normal;
		nUserGender = Gender_UnKnow;
		dtLoginTime = QDateTime::currentDateTime();
		dtLogoutTime = QDateTime::currentDateTime();
	}

	QString getJson() const
	{
		QJsonDocument _doc;
		_doc.setObject(getJsonObject());
		return _doc.toJson();
	}

	QJsonObject getJsonObject() const
	{
		QJsonObject _obj;

		_obj.insert("strUserID", strUserID);
		_obj.insert("strUserName", strUserName);
		_obj.insert("nUserPermission", (int)nUserPermission);
		_obj.insert("nUserGender", (int)nUserGender);
		_obj.insert("strUserPhoneNumber", strUserPhoneNumber);
		_obj.insert("dtLoginTime", dtLoginTime.toSecsSinceEpoch());
		_obj.insert("dtLogoutTime", dtLogoutTime.toSecsSinceEpoch());
		return _obj;
	}

	//根据获取的Json获取具体的数据
	bool getDataFromJson(const QString & strJson)
	{
		if (strJson.isEmpty())
		{
			qDebug() << QString("%1 Json为空,").arg("Cmd_GetProjectInfo");
			return false;
		}
		QJsonParseError parseJsonErr;
		QJsonDocument jsonDoc = QJsonDocument::fromJson(strJson.toUtf8(), &parseJsonErr);
		if (!parseJsonErr.error == QJsonParseError::NoError)
		{
			qDebug() << QString("%1 Json解析错误!Json:%2").arg("Cmd_GetProjectInfo").arg(strJson);
			return false;
		}
		QJsonObject jsonObj = jsonDoc.object();
		return getDataFromJson(jsonObj);
	}

	//根据获取的Json获取具体的数据
	bool getDataFromJson(const QJsonObject & jsonObj)
	{
		strUserID = jsonObj.value("strUserID").toString();
		strUserName = jsonObj.value("strUserName").toString();
		nUserPermission = (UserPermission)jsonObj.value("nUserPermission").toInt();
		nUserGender = (UserGender)jsonObj.value("nUserGender").toInt();
		strUserPhoneNumber = jsonObj.value("strUserPhoneNumber").toString();
		dtLoginTime = QDateTime::fromSecsSinceEpoch(jsonObj.value("dtLoginTime").toInt());
		dtLogoutTime = QDateTime::fromSecsSinceEpoch(jsonObj.value("dtLogoutTime").toInt());
		return true;
	}
};

//系统配置文件
struct ConfigInfo
{
	QString			strServerIP;		//服务器IP
	int				nServerPort;		//服务器端口号
	UserLoginInfo	sUserLogininfo;		//登录用户信息
};

//======================================================== 全局参数 ========================================================
//
extern ConfigInfo g_ConfigInfo;

//枚举的中文描述-用户性别
extern QMap<UserGender, QString> s_mapDescription_UserGender;

//枚举的中文描述-任务状态
extern QMap<TaskStatus, QString> s_mapDescription_TaskStatus;

//枚举的中文描述-任务优先级
extern QMap<TaskPriority, QString> s_mapDescription_TaskPriority;

//枚举的中文描述-项目状态
extern QMap<ProjectInfoStatus, QString> s_mapDescription_ProjectStatus;

//======================================================== 全局方法 ========================================================

//RGB转Int
extern int RGB2Int(int * rgb);					
//int转RGB
extern void Int2RGB(int & nRGB, int * RGB);	

#endif