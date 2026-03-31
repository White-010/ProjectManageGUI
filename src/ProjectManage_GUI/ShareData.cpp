#include "ShareData.h"
#include <QtConcurrent>
#include "WnTcpClient.h"

// 静态成员变量，用于存储单例实例
ShareData * ShareData::s_pInstance = nullptr;
// 互斥锁，用于线程安全
std::mutex ShareData::s_mutex;

//用户信息
QMap<QString, UserInfo> ShareData::s_mapUserInfo;
//项目信息
QMap<QString, ProjectInfo> ShareData::s_mapProjectInfo;

// 获取单例实例的静态方法
ShareData* ShareData::getInstance()
{
	std::lock_guard<std::mutex> lock(s_mutex);
	if (s_pInstance == nullptr) 
		s_pInstance = new ShareData();
	return s_pInstance;
}

// 析构函数，释放单例实例
ShareData::~ShareData()
{
	delete s_pInstance;
	s_pInstance = nullptr;
}

void ShareData::setUserInfo(const UserInfo & info)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	s_mapUserInfo[info.strUserID] = info;
}

void ShareData::setUserInfo(const QList<UserInfo> & listInfo)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	for (const UserInfo & info : listInfo)
		s_mapUserInfo[info.strUserID] = info;
}

void ShareData::setUserInfo(const QMap<QString, UserInfo> & mapData)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	s_mapUserInfo = mapData;
}

void ShareData::getUserInfo(QString strUserID,UserInfo & info)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	info = s_mapUserInfo[strUserID];
}

void ShareData::getUserInfo(QMap<QString, UserInfo> & mapData)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	mapData = s_mapUserInfo;
}

void ShareData::setProjectInfo(const QMap<QString, ProjectInfo> & mapData)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	s_mapProjectInfo = mapData;
}

//设置项目信息
void ShareData::setProjectInfo(const ProjectInfo & info)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	s_mapProjectInfo[info.strProjectName] = info;
}

void ShareData::setProjectInfo(const QList<ProjectInfo> & listInfo)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	for (const ProjectInfo & info : listInfo)
		s_mapProjectInfo[info.strProjectName] = info;
}

void ShareData::getProjectInfo(QMap<QString, ProjectInfo> & mapData)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	mapData = s_mapProjectInfo;
}

void ShareData::getProjectInfo(const QString & strProjectName, ProjectInfo & info)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	info = s_mapProjectInfo[strProjectName];
}
