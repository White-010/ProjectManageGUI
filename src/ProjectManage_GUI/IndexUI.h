#pragma once

#include "DialogBase.h"
#include "ui_IndexUI.h"
#include "ShareHeader.h"

class IndexUI : public DialogBase
{
	Q_OBJECT

public:
	IndexUI(QWidget *parent = Q_NULLPTR);
	~IndexUI();

signals:
	//通知主页，基础数据获取完成
	void sendGetBaseDataSuc();

private:
	void showEvent(QShowEvent *event);

protected slots:
	virtual void slotOnTcpRecv(QString strVal) override;

protected:
	qint64 m_nStart;

private:
	int m_nRecvData = 0;

	Ui::IndexUI ui;
};
