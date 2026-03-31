#include "IndexUI.h"
#include "WnTcpClient.h"
#include "ShareData.h"
#include <QDateTime>

IndexUI::IndexUI(QWidget *parent)
	: DialogBase(parent)
{
	ui.setupUi(this);
	m_nStart = QDateTime::currentDateTime().toSecsSinceEpoch();
	QTimer * m_pTimer = new QTimer();
	connect(m_pTimer, &QTimer::timeout, this, [=] {
		ui.lb_Timer->setText(QDateTime::currentDateTime().toString("yyyy年MM月dd日 hh:mm:ss"));
		qint64 nNow = QDateTime::currentDateTime().toSecsSinceEpoch();
		int nSub = nNow - m_nStart;
		int nHour = nSub / (60 * 60);
		int nMin = nSub / 60;

		ui.lb_Hour->setText(QString::number(nHour));
		ui.lb_Min->setText(QString::number(nMin));
	});
}

IndexUI::~IndexUI()
{
}

void IndexUI::showEvent(QShowEvent *event)
{
	ui.lb_Name->setText(g_ConfigInfo.sUserLogininfo.strUserName);
	return DialogBase::showEvent(event);
}

void IndexUI::slotOnTcpRecv(QString strVal)
{
}