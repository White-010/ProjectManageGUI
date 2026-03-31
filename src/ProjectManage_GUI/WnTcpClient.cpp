#include "WnTcpClient.h"
#include <QJsonObject>
#include <QJsonParseError>

QMap<QString, WnTcpClient * > WnTcpClient::s_mapTcpClient;
WnTcpClient * WnTcpClient::getInstance(QString strKey)
{
	if (!s_mapTcpClient.contains(strKey))
	{
		WnTcpClient * pTcpClient = new WnTcpClient;
		s_mapTcpClient[strKey] = pTcpClient;
	}
	return s_mapTcpClient.value(strKey);
}

WnTcpClient::WnTcpClient(QObject *parent)
	: QObject(parent)
{
	m_pTcpSocket = new QTcpSocket(this);
	connect(m_pTcpSocket, &QTcpSocket::connected, this, &WnTcpClient::slotOnConnect);
	connect(m_pTcpSocket, &QTcpSocket::disconnected, this, &WnTcpClient::slotOnDisConnect);
	connect(m_pTcpSocket, &QTcpSocket::bytesWritten, this, &WnTcpClient::slotOnBytesWritten);
	connect(m_pTcpSocket, &QTcpSocket::readyRead, this, &WnTcpClient::slotOnRead);
	connect(m_pTcpSocket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(slotSocketError(QAbstractSocket::SocketError)));
	connect(m_pTcpSocket, &QTcpSocket::stateChanged, this, &WnTcpClient::slotTCPStateChanged);

	m_pTimerReconnect = new QTimer(this);
	connect(m_pTimerReconnect, &QTimer::timeout, this, &WnTcpClient::slotReConnect);
}

WnTcpClient::~WnTcpClient()
{
}

void WnTcpClient::setServerAddres(QString strIp, int nPort)
{
	m_strIP = strIp;
	m_nPort = nPort;
	m_bConnect = false;
	connectToHost(strIp,nPort);
}

int WnTcpClient::sendTcpAsync(const QString & strCmd)
{
	if (!m_bConnect)
		reConnect();
	return m_pTcpSocket->write(strCmd.toUtf8().data());
}

int WnTcpClient::sendTcpAsync(const char * pData, int nLen)
{
	if (!m_bConnect)
		reConnect();
	return m_pTcpSocket->write(pData,nLen);
}

void WnTcpClient::slotOnConnect()
{
	int i = 0;
	m_bConnect = true;
	m_pTimerReconnect->stop();
}

void WnTcpClient::slotOnDisConnect()
{
	//定时重连
	m_bConnect = false;
	m_pTimerReconnect->start(1000);
}

void WnTcpClient::slotOnBytesWritten(qint64 nWirteLen)
{
	int i = 0;
}

void WnTcpClient::slotOnRead()
{
	m_RecvData.append(m_pTcpSocket->readAll());
	if (m_RecvData.right(6) != TcpEnd)
		return;
	QStringList listVal = QString::fromUtf8(m_RecvData).split(TcpEnd);
	m_RecvData.clear();
	for (const QString & strVal : listVal)
	{
		if (strVal.isEmpty()) continue;
		emit sendRecvData(strVal);
	}
}

void WnTcpClient::slotSocketError(QAbstractSocket::SocketError)
{

}

void WnTcpClient::slotTCPStateChanged(QAbstractSocket::SocketState nState)
{
	int i = 0;
}

void WnTcpClient::slotReConnect()
{
	reConnect();
}

void WnTcpClient::connectToHost(QString ip, int port)
{
	if (m_bConnect)
	{
		if (ip == m_strIP && port == m_nPort)
			return;
		else
			disConnected();
	}

	m_strIP = ip;
	m_nPort = port;

	m_pTcpSocket->connectToHost(m_strIP, m_nPort);
	//if (!m_pTcpClient->waitForConnected(50))
	//{
	//	QString strError = QString("TCP服务连接失败!IP:%1,Port:%2 原因:%3").arg(m_strIP).arg(m_nPort).arg(m_pTcpClient->errorString());
	//	qInfo() << strError;
	//	m_bConnect = false;
	//}
	//else
	//{
	//	m_bConnect = true;
	//}
	//return m_bConnect;
}

void WnTcpClient::disConnected()
{
	m_pTcpSocket->disconnectFromHost();
	m_pTcpSocket->close();
	m_pTcpSocket->abort();
}

bool WnTcpClient::connectToHost_Sync(QString ip, int port)
{
	m_strIP = ip;
	m_nPort = port;

	m_pTcpSocket->connectToHost(m_strIP, m_nPort);
	if (!m_pTcpSocket->waitForConnected(500))
	{
		QString strError = QString("TCP服务连接失败!IP:%1,Port:%2 原因:%3").arg(m_strIP).arg(m_nPort).arg(m_pTcpSocket->errorString());
		qInfo() << strError;
		m_bConnect = false;
	}
	else
	{
		m_bConnect = true;
	}
	return m_pTcpSocket;
}

QString WnTcpClient::sendTcp_Sync(const QString & strCmd, int nWaitBack /*= 500*/)
{
	if (!m_bConnect)
		reConnect();
	m_pTcpSocket->readAll();
	disconnect(m_pTcpSocket, &QTcpSocket::readyRead, this, &WnTcpClient::slotOnRead);
	m_pTcpSocket->write(strCmd.toUtf8().data());
	m_pTcpSocket->waitForBytesWritten(nWaitBack);

	QString strVal;

	if (m_pTcpSocket->waitForReadyRead(nWaitBack)) {
		qint64 bytesToRead = m_pTcpSocket->bytesAvailable();
		if (bytesToRead > 0) {
			QByteArray receivedData = m_pTcpSocket->read(bytesToRead);
			strVal = QString::fromLocal8Bit(receivedData);
		}
		else {
			qDebug() << "No data available yet.";
		}
	}

	//QByteArray Alldata;
	//if (m_pTcpSocket->waitForReadyRead(nWaitBack))
	//	Alldata = m_pTcpSocket->readAll();
	//Alldata = m_pTcpSocket->readAll();
	//QString strVal = QString::fromLocal8Bit(Alldata);
	connect(m_pTcpSocket, &QTcpSocket::readyRead, this, &WnTcpClient::slotOnRead);
	return strVal;
}