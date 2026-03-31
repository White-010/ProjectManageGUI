#pragma once

#include "ui_TeamUI.h"
#include "DialogBase.h"
#include "ShareHeader.h"
#include <QtCharts>

struct BarSetInfo
{
	QString strBarsetName;
	float	fBarVolume;
};

struct SeriesInfo
{
	QString strSeriesName;
	QList<BarSetInfo> lstBarSet;
};

struct BarSetStackInfo
{
	QString strYardNo;
	QString strStackNo;
	float fStackVolume;
	QBarSet * pBarSer = nullptr;

	void operator=(BarSetStackInfo* info)
	{
		strYardNo = info->strYardNo;
		strStackNo = info->strStackNo;
		fStackVolume = info->fStackVolume;
		pBarSer = info->pBarSer;
	}
};

struct BarSeriesYardInfo
{
	QString strYardNo;
	float fYardVolume;
	QHorizontalBarSeries * pBarSeries = nullptr;
	QMap<QString, BarSetStackInfo> mapStackBarset;

	void operator=(BarSeriesYardInfo* info)
	{
		strYardNo = info->strYardNo;
		fYardVolume = info->fYardVolume;
		pBarSeries = info->pBarSeries;
		mapStackBarset = info->mapStackBarset;
	}
};

class TeamEditUI;
class TeamMemberAdd;
class TeamUI : public DialogBase
{
	Q_OBJECT

public:
	TeamUI(QWidget *parent = Q_NULLPTR);
	~TeamUI();

	//初始化界面
	virtual void initUI() override;

protected:
	//事件-界面显示
	virtual void showEvent(QShowEvent *event);

	void initCharts();

	void refreshChart(QList<BarSetInfo>);

	//刷新表格
	void refershTable(const QList<TaskInfo> &);
protected slots:
	//接收TCP数据
	virtual void slotOnTcpRecv(QString strVal) override;

	//查询数据
	void slotQueryData();
	//========分页====
	//当前页显示行
	void on_le_Row_editingFinished();
	//首页
	void on_btn_FirstPage_clicked();
	//上一页
	void on_btn_upPage_clicked();
	//下一页
	void on_btn_NextPage_clicked();
	//跳转页
	void on_btn_Jump_clicked();
	//尾页
	void on_btn_LastPage_clicked();

	//团队成员界面
	void on_btn_TeamMemberList_clicked();
	//任务查看界面
	void on_btn_TaskList_clicked();
	////任务统计界面
	//void on_btn_TaskStatistic_clicked();
	////任务评分界面
	//void on_btn_TeamMenberScore_clicked();

	//新建团队
	void on_btn_CreateTeam_clicked();
	//退出团队
	void on_btn_QuitTeam_clicked();
	//新增团队成员
	void on_btn_AddTeamMember_clicked();

	//加载当前用户所在的团队信息
	void slotloadTeanData();

	//统计
	void on_btn_Statistics_clicked();

private:
	//加载当前团队的成员列表信息
	void loadTeamMemberData();
	//加载当前团队的成员用户信息
	void loadTeamUserData();
	//刷新团队用户信息表格
	void refreshTeamMemberUI();

private:
	//当前用户所在的团队信息
	TeamInfo m_TeamInfo;
	QMap<QString, TeamMember> m_mapTeamMember;

	//团队编辑界面
	TeamEditUI * m_pTeamEdit = nullptr;
	//团队成员新增界面
	TeamMemberAdd * m_pTeamMemberAdd = nullptr;

	//====分页
	int m_iPageRow = 10;		//每页行数
	int m_iCurrentPage = 1;		//当前页
	int m_iAllPage = 1;			//总页数
	int m_iAllCount = 0;		//总数据行数

	QMap<int, TaskInfo> m_mapTaskInfo;				//当前记录的项目任务数据
	//QMap<QString, ProjectInfo> m_mapProjectInfo;	//当前记录的项目信息
	QMap<QString, UserInfo> m_mapUserInfo;			//当前记录的用户信息

	QBarCategoryAxis * m_AxisX = nullptr;
	QValueAxis * m_AxisY = nullptr;
	QChart * m_BarChar = nullptr;

	Ui::TeamUI ui;
};
