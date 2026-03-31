#include "NoteUI.h"
#include "WnTcpClient.h"
#include "NoteCatalogDlg.h"

void classifyNoteCatalogs(QMap<int, NoteCatalog *> mapAllNode, QList<NoteCatalog *> & listResult)
{
	listResult.clear();
	for (NoteCatalog * info : mapAllNode)
	{
		if (!mapAllNode.contains(info->nParentNode)) continue;
		mapAllNode[info->nParentNode]->listChildNote.push_back(info);
		if (info->nParentNode == 1)
			listResult.push_back(info);
	}
}

NoteUI::NoteUI(QWidget *parent)
	: DialogBase(parent)
{
	ui.setupUi(this);
	initUI();
	ui.le_Title->clear();
	ui.te_Conntent->clear();
	ui.stackedWidget->setCurrentIndex(0);
	connect(ui.le_Serach, &QLineEdit::editingFinished, this, &NoteUI::slotQueryData);
}

NoteUI::~NoteUI()
{
}

void NoteUI::initUI()
{
	ui.treeWidget->setHeaderLabel("个人笔记");  // 设置表头
	ui.treeWidget->setContextMenuPolicy(Qt::CustomContextMenu);  // 启用自定义右键菜单
	connect(ui.treeWidget, &QTreeWidget::customContextMenuRequested, this, &NoteUI::slotOnTreeCustomContextMenuRequested);
	connect(ui.treeWidget, &QTreeWidget::itemClicked, this, &NoteUI::slotOnTreeItemClicked);

	m_pMenu = new QMenu;
	m_pActionAddNoteCatalog = new QAction("添加目标");
	connect(m_pActionAddNoteCatalog, &QAction::triggered, this, &NoteUI::slotOnActionAddNoteCatalog);
	m_pActionAddNote = new QAction("新增笔记");
	connect(m_pActionAddNote, &QAction::triggered, this, &NoteUI::slotOnActionAddNote);
	m_pActionDel = new QAction("删除");
	connect(m_pActionDel, &QAction::triggered, this, &NoteUI::slotOnActionDel);
	m_pMenu->addAction(m_pActionAddNoteCatalog);
	m_pMenu->addAction(m_pActionAddNote);
	m_pMenu->addAction(m_pActionDel);
}

//接收数据
void NoteUI::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);

	if (_CmdID == Request_NoteCatalogQuery)
	{
		RequestCmd_NoteCatalogQuery RequestInfo;
		RequestInfo.getDataFromJson(strVal);

		m_listNoetCatalog = RequestInfo.listNoteCatalog;
		reloadNoteCatalog(m_listNoetCatalog);
	}
	else if (_CmdID == Request_NoteCatalogOperation)
	{
		RequestCmd_NoteCatalogOperation RequestInfo;
		RequestInfo.getDataFromJson(strVal);
		//if (RequestInfo.sNoteCatalog.nParentNode != 0)
		//{
		ui.le_Title->setText(RequestInfo.sNoteCatalog.strNoteName);

		//	m_CurrentNoteInfo = NoteInfo();
		//	m_CurrentNoteInfo.nCatalogNode = RequestInfo.sNoteCatalog.nParentNode;
		//	m_CurrentNoteInfo.strNoteTitle = RequestInfo.sNoteCatalog.strNoteName;
		//	RequestCmd_NoteOperation info;
		//	info.nOperationTypeType = Operation_Insert;		//操作类型
		//	info.sNoteInfo = m_CurrentNoteInfo;				//笔记信息
		//	QString strCmd = info.getCmdFromData();
		//	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
		//}
		slotQueryData();
	}
	else if(_CmdID == Request_NoteQuery)
	{
		RequestCmd_NoteQuery RequestInfo;
		RequestInfo.getDataFromJson(strVal);
		if (RequestInfo.sNoteInfo.nNotoID == 0)
		{
			ui.le_Title->setText("新笔记");
			ui.te_Conntent->setText("");
			m_CurrentNoteInfo = NoteInfo();
			m_CurrentNoteInfo.nCatalogNode = RequestInfo.nNoteID;
		}
		else
		{
			m_mapNoteinfo[RequestInfo.nNoteID] = RequestInfo.sNoteInfo;
			ui.le_Title->setText(RequestInfo.sNoteInfo.strNoteTitle);
			ui.te_Conntent->setText(RequestInfo.sNoteInfo.strNoteContent);
		}
	}
	else if (_CmdID == Request_NoteOperation)
	{
		RequestCmd_NoteOperation RequestInfo;
		RequestInfo.getDataFromJson(strVal);
		m_CurrentNoteInfo = RequestInfo.sNoteInfo;
		slotQueryData();
	}
}

void NoteUI::slotQueryData()
{
	RequestCmd_NoteCatalogQuery info;
	//项目ID
	info.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	QString strCmd = info.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

void NoteUI::slotOnItemClicked(QListWidgetItem * pItem)
{
	RequestCmd_NoteQuery info;
	info.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	info.nNoteID = pItem->data(Qt::UserRole).toInt();
	QString strCmd = info.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

void NoteUI::on_btn_Save_clicked()
{
	if (m_CurrentNoteInfo.nNotoID == 0)
	{
		//m_CurrentNoteInfo.nCatalogNode = RequestInfo.sNoteCatalog.nParentNode;
		m_CurrentNoteInfo.strNoteTitle = ui.le_Title->text();
		m_CurrentNoteInfo.strNoteContent = ui.te_Conntent->toPlainText();

		RequestCmd_NoteOperation info;
		info.nOperationTypeType = Operation_Insert;		//操作类型
		info.sNoteInfo = m_CurrentNoteInfo;				//笔记信息
		QString strCmd = info.getCmdFromData();
		WnTcpClient::getInstance()->sendTcpAsync(strCmd);
	}
	else
	{
		m_CurrentNoteInfo.strNoteTitle = ui.le_Title->text();
		m_CurrentNoteInfo.strNoteContent = ui.te_Conntent->toPlainText();
		RequestCmd_NoteOperation info;
		info.nOperationTypeType = Operation_Update;		//操作类型
		info.sNoteInfo = m_CurrentNoteInfo;				//笔记信息
		QString strCmd = info.getCmdFromData();
		WnTcpClient::getInstance()->sendTcpAsync(strCmd);
	}
}

void NoteUI::slotOnActionAddNote()
{
	m_CurrentNoteInfo.nCatalogNode = ui.treeWidget->currentItem()->data(0, Qt::UserRole).toInt();
	//先添加节点
	QString strTitleName = "新笔记";
	RequestCmd_NoteCatalogOperation info;
	info.nOperationTypeType = Operation_Insert;				//操作类型
	info.sNoteCatalog.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;				//用户ID
	info.sNoteCatalog.nParentNode = m_CurrentNoteInfo.nCatalogNode;						//父类节点ID	（0为原节点）
	info.sNoteCatalog.strNoteName = strTitleName;			//节点名称

	QString strCmd = info.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

void NoteUI::slotOnActionAddNoteCatalog()
{
	NoteCatalogDlg CataDlg;
	CataDlg.exec();
	QString strTitleName = CataDlg.getTitleName();
	RequestCmd_NoteCatalogOperation info;
	info.nOperationTypeType = Operation_Insert;				//操作类型
	info.sNoteCatalog.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;				//用户ID
	info.sNoteCatalog.nParentNode = 0;						//父类节点ID	（0为原节点）
	info.sNoteCatalog.strNoteName = strTitleName;			//节点名称

	QString strCmd = info.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

void NoteUI::slotOnActionDel()
{
	//先看删除的是目录还是标题
	int nNoteID = ui.treeWidget->currentItem()->data(0,Qt::UserRole).toInt();
	for (const NoteCatalog & _CateInfo : m_listNoetCatalog)
	{
		if (_CateInfo.nAutoNode != nNoteID) continue;

		RequestCmd_NoteCatalogOperation info;
		info.nOperationTypeType = Operation_Delete;		//操作类型
		info.sNoteCatalog = _CateInfo;					//笔记目录信息
		QString strCmd = info.getCmdFromData();
		WnTcpClient::getInstance()->sendTcpAsync(strCmd);

		//if (_CateInfo.nParentNode == 0)
		//{
		//	RequestCmd_NoteCatalogOperation info;
		//	info.nOperationTypeType = Operation_Delete;		//操作类型
		//	info.sNoteCatalog = _CateInfo;					//笔记目录信息
		//	QString strCmd = info.getCmdFromData();
		//	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
		//}
		//else
		//{
		//	RequestCmd_NoteOperation info;
		//	info.nOperationTypeType = Operation_Delete;					//操作类型
		//	if (m_mapNoteinfo.contains(_CateInfo.nAutoNode))
		//		info.sNoteInfo = m_mapNoteinfo[_CateInfo.nAutoNode];		//笔记信息
		//	else
		//		info.sNoteInfo.nNotoID = _CateInfo.nAutoNode;		//笔记信息
		//	QString strCmd = info.getCmdFromData();
		//	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
		//}
	}
}

void NoteUI::slotOnTreeItemClicked(QTreeWidgetItem * pItem, int nNum)
{
	if (pItem == nullptr) return;
	int nNoteID = pItem->data(0, Qt::UserRole).toInt();
	for (const NoteCatalog & info : m_listNoetCatalog)
	{
		if (info.nAutoNode != nNoteID) continue;
		if (info.nParentNode == 0) return;
		RequestCmd_NoteQuery info;
		info.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
		info.nNoteID = nNoteID;
		QString strCmd = info.getCmdFromData();
		WnTcpClient::getInstance()->sendTcpAsync(strCmd);
		break;
	}
}

void NoteUI::slotOnTreeCustomContextMenuRequested(const QPoint& pos)
{
	// 获取鼠标位置对应的节点
	QTreeWidgetItem * pItem = ui.treeWidget->itemAt(pos);
	// 根据是否有节点显示不同菜单
	if (pItem)
	{
		// 有节点：显示“删除”
		m_pActionAddNoteCatalog->setVisible(false);
		m_pActionAddNote->setVisible(false);
		int nNoteID = pItem->data(0, Qt::UserRole).toInt();
		//判断当前节点是否是0节点
		for (const NoteCatalog & info : m_listNoetCatalog)
		{
			if (info.nAutoNode != nNoteID) continue;
			if (info.nParentNode == 0)
			{
				m_pActionAddNote->setVisible(true);
				break;
			}
		}

		m_pActionDel->setVisible(true);
	}
	else 
	{
		// 无节点（空白处）：显示“添加”
		m_pActionAddNoteCatalog->setVisible(true);
		m_pActionAddNote->setVisible(false);
		m_pActionDel->setVisible(false);
	}
	// 在鼠标位置显示菜单
	m_pMenu->exec(QCursor::pos());
}

//事件-界面显示
void NoteUI::showEvent(QShowEvent *event)
{
	QTimer::singleShot(500,this,&NoteUI::slotQueryData);
	return DialogBase::showEvent(event);
}

void NoteUI::reloadNoteCatalog(QList<NoteCatalog> listNoteCatalog)
{
	QString strSerach = ui.le_Serach->text();
	if (strSerach.isEmpty())
	{
		ui.treeWidget->clear();
		QMap<int, QTreeWidgetItem*> m_mapTopTreeItem;
		//创建主节点
		for (const NoteCatalog & info : listNoteCatalog)
		{
			if (info.nParentNode == 0)
			{
				QTreeWidgetItem * pTopItem = new QTreeWidgetItem({ info.strNoteName });
				pTopItem->setData(0, Qt::UserRole, info.nAutoNode);
				ui.treeWidget->addTopLevelItem(pTopItem);
				m_mapTopTreeItem[info.nAutoNode] = pTopItem;
			}
		}
		for (const NoteCatalog & info : listNoteCatalog)
		{
			if (info.nParentNode == 0) continue;
			QTreeWidgetItem * pTopItem = new QTreeWidgetItem({ info.strNoteName });
			pTopItem->setData(0, Qt::UserRole, info.nAutoNode);
			if (m_mapTopTreeItem.contains(info.nParentNode))
				m_mapTopTreeItem[info.nParentNode]->addChild(pTopItem);
		}
	}
	else
	{
		disconnect(ui.listWidget, &QListWidget::itemClicked, this, &NoteUI::slotOnItemClicked);
		ui.listWidget->clear();
		//刷新表格
		for (const NoteCatalog & info : listNoteCatalog)
		{
			if (info.nParentNode != 0 && info.strNoteName.contains(strSerach))
			{
				QListWidgetItem * pItem = new QListWidgetItem;
				pItem->setData(Qt::UserRole,info.nAutoNode);
				ui.listWidget->addItem(pItem);
			}
		}
		disconnect(ui.listWidget, &QListWidget::itemClicked, this, &NoteUI::slotOnItemClicked);
	}
}
