#include "DialogBase.h"
#include "WnTcpClient.h"

DialogBase::DialogBase(QWidget * parent, bool bMaxWindw, bool MoveforParent, Qt::WindowFlags f)
	: WnDialog(parent, bMaxWindw, MoveforParent, f)
{
	//initUI();
}

DialogBase::~DialogBase()
{

}

void DialogBase::showEvent(QShowEvent *event)
{
	connect(WnTcpClient::getInstance(), &WnTcpClient::sendRecvData, this, &DialogBase::slotOnTcpRecv);
}

void DialogBase::hideEvent(QHideEvent *event)
{
	disconnect(WnTcpClient::getInstance(), &WnTcpClient::sendRecvData, this, &DialogBase::slotOnTcpRecv);
}
