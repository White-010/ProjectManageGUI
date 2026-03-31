#pragma once

#include <QObject>
#include <iostream>
#include <mutex>
#include <string>

#include "ShareStruct.h"

class ShareData : public QObject
{
	Q_OBJECT

public:
	// 获取单例实例的静态方法
	static ShareData* getInstance();
	// 析构函数，释放单例实例
	~ShareData();

	//设置用户信息
	void setUserInfo(const UserInfo &);
	void setUserInfo(const QList<UserInfo> &);
	void setUserInfo(const QMap<QString,UserInfo> &);
	//获取用户信息
	void getUserInfo(QString strUserID, UserInfo &);
	void getUserInfo(QMap<QString,UserInfo> &);

	//设置项目信息
	void setProjectInfo(const ProjectInfo &);
	void setProjectInfo(const QList<ProjectInfo> &);
	void setProjectInfo(const QMap<QString, ProjectInfo> &);
	//获取项目信息
	void getProjectInfo(QMap<QString, ProjectInfo> &);
	void getProjectInfo(const QString &, ProjectInfo &);

private:
	// 私有构造函数，防止外部实例化
	ShareData() = default;
	// 禁用拷贝构造函数和赋值运算符
	ShareData(const ShareData&) = delete;
	ShareData& operator=(const ShareData&) = delete;

	// 静态成员变量，用于存储单例实例
	static ShareData * s_pInstance;
	// 互斥锁，用于线程安全
	static std::mutex s_mutex;

	//====共享数据====
	//用户信息
	static QMap<QString, UserInfo> s_mapUserInfo;
	//项目信息
	static QMap<QString,ProjectInfo> s_mapProjectInfo;

};
