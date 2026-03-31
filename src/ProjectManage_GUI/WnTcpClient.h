#pragma once

#include <QObject>
#include <QTcpSocket>
#include <QTimer>

#include "ShareHeader.h"

#define WaitTime 3000		//等待超时时长

class WnTcpClient : public QObject
{
	Q_OBJECT

public:
	static WnTcpClient * getInstance(QString strKey = QString("Default"));

	WnTcpClient(QObject *parent = nullptr);
	~WnTcpClient();

	//是否是使用结束符
	void setUserEndSymbol(bool bUser) { m_bUserEnd = bUser; };
	//设置服务端地址
	void setServerAddres(QString strIp, int nPort);
	//发送Tcp命令-异步
	int sendTcpAsync(const QString &);	
	//发送Tcp命令-异步  使用 toUtf8()
	int sendTcpAsync(const char *,int nLen);
	//连接到服务器
	void connectToHost(QString ip, int port);
	//重连服务器
	void reConnect() { connectToHost(m_strIP, m_nPort); };
	//断开连接服务器
	void disConnected();

	//连接到服务器-同步
	bool connectToHost_Sync(QString ip, int port);
	//发送Tcp命令-同步
	QString sendTcp_Sync(const QString &, int nWaitBack = 500);
signals:
	void sendRecvData(QString);						//信号 - 发送获取到的数据

private slots:
	void slotOnConnect();									//槽函数 - 服务器连接成功
	void slotOnDisConnect();								//槽函数 - 服务器断开连接
	void slotOnBytesWritten(qint64);						//槽函数 - 写入信息
	void slotOnRead();										//槽函数 - 获取到信息
	void slotSocketError(QAbstractSocket::SocketError);		//槽函数 - TCP故障信息
	void slotTCPStateChanged(QAbstractSocket::SocketState);	//槽函数 - TCP状态信息改变
	void slotReConnect();

private:
	//TCP-Socket 指针
	QTcpSocket * m_pTcpSocket;
	//TCP服务端IP地址
	QString			m_strIP;
	//TCP服务端断开
	int				m_nPort;
	//TCP服务端是否连接
	bool			m_bConnect = false;
	//读取到的数据
	QByteArray		m_RecvData;
	QTimer * m_pTimerReconnect = nullptr;

	bool m_bUserEnd = false;
	static QMap<QString, WnTcpClient * > s_mapTcpClient;
};
