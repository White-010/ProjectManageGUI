#include "ProjectListUI.h"
#include "WnTcpClient.h"
#include "ProjectPreview.h"
#include "ShareData.h"
#include "ProjectEdit.h"
#include "ProjectTaskUI.h"
#include "Messagebox.h"

ProjectListUI::ProjectListUI(QWidget *parent)
	: DialogBase(parent)
{
	ui.setupUi(this);
	initUI();

	connect(ui.rb_AllStatus, &QRadioButton::clicked, this, &ProjectListUI::slotQueryData);
	connect(ui.rb_Runing, &QRadioButton::clicked, this, &ProjectListUI::slotQueryData);
	connect(ui.rb_WaitStart, &QRadioButton::clicked, this, &ProjectListUI::slotQueryData);
	connect(ui.rb_Completion, &QRadioButton::clicked, this, &ProjectListUI::slotQueryData);
	connect(ui.le_Search, &QLineEdit::editingFinished, this, &ProjectListUI::slotQueryData);
}

ProjectListUI::~ProjectListUI()
{
}

//初始化界面
void ProjectListUI::initUI()
{
	QList<ProjectPreview *> listWidget = ui.scrollAreaWidgetContents->findChildren<ProjectPreview *>();
	for (int i = 0; i < listWidget.size(); i++)
	{
		listWidget[i]->hide();
		listWidget[i]->deleteLater();
	}
	listWidget.clear();

	m_pProjectEdit = new ProjectEdit;
	connect(m_pProjectEdit, &ProjectEdit::sendRefreshProject,this,&ProjectListUI::slotQueryData);

	m_pProjectTaskUI = new ProjectTaskUI;
	connect(m_pProjectTaskUI, &ProjectTaskUI::sendShowProjectList, this, &ProjectListUI::slotShowProjectList);
	ui.stackedWidget->addWidget(m_pProjectTaskUI);
	ui.stackedWidget->setCurrentIndex(0);

	ui.rb_Runing->setChecked(true);
}

//事件-界面显示
void ProjectListUI::showEvent(QShowEvent * event)
{
	m_CurrentProject = ProjectInfo();
	QTimer::singleShot(100, this, &ProjectListUI::slotQueryData);
	return DialogBase::showEvent(event);
}

//接收数据
void ProjectListUI::slotOnTcpRecv(QString strVal)
{
	RequestID _CmdID = (RequestID)strVal.left(4).toInt();
	strVal = strVal.remove(0, 4);
	if (_CmdID == Request_ProjectQueryUser)
	{
		RequestCmd_ProjectQueryUser RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		QMap<QString, ProjectInfo> _mapProject;
		for (const auto & info : RequestCmd.listInfo)
		{
			ShareData::getInstance()->setProjectInfo(info);
			_mapProject[info.strProjectName] = info;
		}
		m_mapProjectInfo.clear();
		ShareData::getInstance()->getProjectInfo(m_mapProjectInfo);
		reloadUI(_mapProject);
	}
	else if (_CmdID == Request_ProjectOperation)
	{
		RequestCmd_ProjectOperation RequestCmd;
		RequestCmd.getDataFromJson(strVal);
		if (RequestCmd.nOperationTypeType == Operation_Delete)
		{
			if (RequestCmd.nRet == 1)
			{
				Messagebox::information("提示", "删除项目成功!");
				slotQueryData();
			}
			else
			{
				Messagebox::information("提示", "删除项目失败:" + RequestCmd.strError);
			}
		}
	}
}

//查询数据
void ProjectListUI::slotQueryData()
{
	RequestCmd_ProjectQueryUser RequestCmd;
	RequestCmd.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
	if (ui.rb_Runing->isChecked())
		RequestCmd.Conditions_Status = Project_Runing;
	else if (ui.rb_WaitStart->isChecked())
		RequestCmd.Conditions_Status = Project_Wait;
	else if (ui.rb_Completion->isChecked())
		RequestCmd.Conditions_Status = Project_Completion;
	RequestCmd.Conditions_ContentFuzzyQuery = ui.le_Search->text();

	QString strCmd = RequestCmd.getCmdFromData();
	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
}

//项目框单击事件
void ProjectListUI::slotOnProjectPreviewClicked()
{
	ProjectPreview * pSendCover = dynamic_cast<ProjectPreview*>(sender());
	if (pSendCover == nullptr) return;
	QList<ProjectPreview *> _listCover = ui.scrollAreaWidgetContents->findChildren<ProjectPreview *>();
	for (auto * _Cover : _listCover)
	{
		if (_Cover != pSendCover)
			_Cover->setDefaultStyle();
	}
	pSendCover->setCheckStyle();
	m_CurrentProject = pSendCover->getProjectInfo();
}

//项目框双击事件
void ProjectListUI::slotOnProjectPreviewDoubleClicked(const ProjectInfo & info)
{
	m_pProjectTaskUI->setProjectInfo(info);
	ui.stackedWidget->setCurrentWidget(m_pProjectTaskUI);
}

//编辑项目
void ProjectListUI::on_btn_Create_clicked()
{
	ProjectInfo info;
	m_pProjectEdit->setProjectInfo(info);
	m_pProjectEdit->exec();
}

////删除项目
//void ProjectListUI::on_btn_Delete_clicked()
//{
//	if (m_CurrentProject.strProjectName.isEmpty()) return;
//	if (QMessageBox::Ok == QMessageBox::information(nullptr,"提示",QString("是否删除项目:%1？").arg(m_CurrentProject.strProjectName), QMessageBox::Ok | QMessageBox::No))
//	{
//		RequestCmd_ProjectOperation RequestCmd;
//		RequestCmd.nOperationTypeType = Operation_Delete;
//		RequestCmd.sProjectInfo = m_CurrentProject;
//
//		QString strCmd = RequestCmd.getCmdFromData();
//		WnTcpClient::getInstance()->sendTcpAsync(strCmd);
//	}
//}

////根据条件筛选显示项目预览
//void ProjectListUI::slotFiltrateProjectPreview()
//{
//	QList<ProjectPreview *> _listCover = ui.scrollAreaWidgetContents->findChildren<ProjectPreview *>();
//	ProjectInfoStatus _status = Project_UnKnow;
//	if (ui.rb_Runing->isChecked())
//		_status = Project_Runing;
//	else if (ui.rb_WaitStart->isChecked())
//		_status = Project_Wait;
//	else if (ui.rb_Completion->isChecked())
//		_status = Project_Completion;
//	QString strSearchText = ui.le_Search->text();
//
//	for (auto * pItem : _listCover)
//	{
//		if (_status == Project_UnKnow)
//			pItem->setVisible(true);
//		else if (_status == pItem->getProjectInfo().nProjectStatus)
//			pItem->setVisible(true);
//		else if (!strSearchText.isEmpty() && pItem->getProjectInfo().strProjectName.contains(strSearchText))
//			pItem->setVisible(true);
//		else 
//			pItem->setVisible(false);
//	}
//}

////刷新项目数据
//void ProjectListUI::slotRefreshData()
//{
//	//QMap<QString, ProjectInfo> mapProjectInfo;						//所有项目信息
//	//ShareData::getInstance()->getProjectInfo(mapProjectInfo);
//
//	RequestCmd_ProjectQueryUser RequestCmd;
//	RequestCmd.strUserID = g_ConfigInfo.sUserLogininfo.strUserID;
//	if (ui.rb_Runing->isChecked())
//		RequestCmd.Conditions_Status = Project_Runing;
//	else if (ui.rb_WaitStart->isChecked())
//		RequestCmd.Conditions_Status = Project_Wait;
//	else if (ui.rb_Completion->isChecked())
//		RequestCmd.Conditions_Status = Project_Completion;
//	RequestCmd.Conditions_ContentFuzzyQuery = ui.le_Search->text();
//
//	QString strCmd = RequestCmd.getCmdFromData();
//	WnTcpClient::getInstance()->sendTcpAsync(strCmd);
//}

//显示项目列表界面
void ProjectListUI::slotShowProjectList()
{
	ui.stackedWidget->setCurrentIndex(0);
	slotQueryData();
}

//重新加载项目预览界面
void ProjectListUI::reloadUI(const QMap<QString, ProjectInfo> & mapProjectInfo)
{
	//对所有项目进行排序，以执行中项目->执行任务数->紧急事项
	QMap<int, QList<ProjectInfo>> mapProjectSort;
	for (const auto & info : mapProjectInfo)
		mapProjectSort[info.nProjectTaskExecution].push_back(info);
	QList<ProjectInfo> listProject;
	for (const auto & listInfo : mapProjectSort)
	{
		for (const auto & info : listInfo)
		{
			if (info.nProjectStatus == ProjectInfoStatus::Project_Runing)
				listProject.insert(0, info);
			else
				listProject.push_back(info);
		}
	}

	QList<ProjectPreview *> _listCover = ui.scrollAreaWidgetContents->findChildren<ProjectPreview *>();
	for (int i = 0; i < listProject.size(); i++)
	{
		if (i < _listCover.size())
		{
			_listCover[i]->setProjectInfo(listProject[i]);
			_listCover[i]->show();
		}
		else
		{
			//ProjectPreview * pCover = new ProjectPreview(ui.scrollAreaWidgetContents);
			ProjectPreview * pCover = new ProjectPreview;
			connect(pCover, &ProjectPreview::sendMouseClicked, this, &ProjectListUI::slotOnProjectPreviewClicked);
			connect(pCover, &ProjectPreview::sendMouseDoubleClicked, this, &ProjectListUI::slotOnProjectPreviewDoubleClicked);
			pCover->setProjectInfo(listProject[i]);
			ui.gridLayout_Project->addWidget(pCover);
		}
	}
	for (int i = listProject.size(); i < _listCover.size(); i++)
		_listCover[i]->hide();
}
