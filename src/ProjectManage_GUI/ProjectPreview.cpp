#include "ProjectPreview.h"
#include "ShareData.h"

ProjectPreview::ProjectPreview(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	setDefaultStyle();
}

ProjectPreview::~ProjectPreview()
{
}

void ProjectPreview::setProjectInfo(ProjectInfo _info)
{
	m_ProjectInfo = _info;

	UserInfo _userInfo;
	ShareData::getInstance()->getUserInfo(m_ProjectInfo.strManangeUser, _userInfo);

	ui.lb_Title->setText(m_ProjectInfo.strProjectName);
	ui.lb_Status->setText(s_mapDescription_ProjectStatus[m_ProjectInfo.nProjectStatus]);
	ui.lb_ProjectLader->setText(_userInfo.strUserName);
	ui.lb_TaskNumber->setText(QString::number(m_ProjectInfo.nProjectTaskExecution));
	ui.lb_Progress->setText(m_ProjectInfo.strProjectProgress);
	ui.lb_Urgency->setText(m_ProjectInfo.strUrgency);
}	

void ProjectPreview::setDefaultStyle()
{
	m_bCheckState = false;
	this->setStyleSheet(QString("#MainWindow{border-image:none;border:1px solid rgb(255, 255, 255)}"));
}

void ProjectPreview::setCheckStyle()
{
	m_bCheckState = true;
	this->setStyleSheet(QString("#MainWindow{border-image:none;background-color: rgba(26, 217, 255, 80);border:3px solid rgb(124, 216, 255)}"));
}

void ProjectPreview::mousePressEvent(QMouseEvent *event)
{
	m_bCheckState = true;
	this->setStyleSheet(QString("#MainWindow{border-image:none;background-color: rgba(26, 217, 255, 80);border:3px solid rgb(124, 216, 255);}QLabel{background:none;border:none;}"));
	emit sendMouseClicked();
}

void ProjectPreview::mouseDoubleClickEvent(QMouseEvent *event)
{
	m_bCheckState = true;
	this->setStyleSheet(QString("#MainWindow{border-image:none;background-color: rgba(26, 217, 255, 80);border:5px solid rgb(124, 216, 255)}"));
	emit sendMouseDoubleClicked(m_ProjectInfo);
}
