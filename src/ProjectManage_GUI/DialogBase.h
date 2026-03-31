#pragma once

#include "WnDialog.h"

class DialogBase : public WnDialog
{
	Q_OBJECT

public:
	DialogBase(QWidget * parent = nullptr, bool bMaxWindow = false, bool isMove = false, Qt::WindowFlags f = Qt::WindowFlags());
	virtual ~DialogBase();

	virtual void initUI() {};
protected slots:
	virtual void slotOnTcpRecv(QString strVal) = 0;

protected:
	virtual void showEvent(QShowEvent *event) override;
	virtual void hideEvent(QHideEvent *event) override;

protected:
	bool m_nWaitRecv = false;		//等待数据返回
};
