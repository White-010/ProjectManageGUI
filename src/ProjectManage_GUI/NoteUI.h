#pragma once

#include <QMenu>
#include "ui_NoteUI.h"
#include "DialogBase.h"
#include "ShareHeader.h"

class NoteUI : public DialogBase
{
	Q_OBJECT

public:
	NoteUI(QWidget *parent = Q_NULLPTR);
	~NoteUI();

	//初始化界面
	virtual void initUI() override;

protected slots:
	//接收数据
	virtual void slotOnTcpRecv(QString strVal) override;

	void slotQueryData();
	void slotOnItemClicked(QListWidgetItem *);
	void on_btn_Save_clicked();
	void slotOnActionAddNote();
	void slotOnActionAddNoteCatalog();
	void slotOnActionDel();

	void slotOnTreeItemClicked(QTreeWidgetItem *,int nNum);

	void slotOnTreeCustomContextMenuRequested(const QPoint&);
protected:
	//事件-界面显示
	virtual void showEvent(QShowEvent *event) override;
	//重新加载日志目录
	void reloadNoteCatalog(QList<NoteCatalog>);

private:
	QList<NoteCatalog> m_listNoetCatalog;
	QMap<int, NoteInfo> m_mapNoteinfo;

	QMenu * m_pMenu = nullptr;
	QAction * m_pActionAddNoteCatalog = nullptr;
	QAction * m_pActionAddNote = nullptr;
	QAction * m_pActionDel = nullptr;

	NoteInfo m_CurrentNoteInfo;
	Ui::NoteUI ui;
};
