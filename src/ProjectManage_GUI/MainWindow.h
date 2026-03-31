#pragma once

#include "DialogBase.h"
#include "ui_MainWindow.h"
#include "ShareHeader.h"

class LoginUI;
class IndexUI;
class SystemSetUI;
class PersionUI;
class TeamUI;
class ProjectListUI;
class NoteUI;
class MainWindow : public DialogBase
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = Q_NULLPTR);

protected:
	void hideEvent(QHideEvent *event) override;

private slots:
	//主页
	void on_btn_Index_clicked();
	//设置
	void on_btn_SystemSet_clicked();
	//个人
	void on_btn_Persion_clicked();
	//团队
	void on_btn_Team_clicked();
	//项目
	void on_btn_Project_clicked();
	//笔记
	void on_btn_Note_clicked();
	//检查登录
	void slotCheckLogin();

	//关闭
	void on_btn_Close_clicked();
	//最小化
	void on_btn_Minix_clicked();

	//接收TCP数据
	void slotOnTcpRecv(QString);
	//基础数据获取完毕，重新初始化各界面信息
	void slotInit();

	//退出当前账号
	void slotOnQuitUser();

private:
	//加载配置文件
	void LoadConfig();
	//重写默认配置文件
	void ReWriteConfig();

	//获取基础数据
	void getBaseData();
private:
	//主页
	IndexUI * m_pIndexUI = nullptr;
	//系统
	SystemSetUI * m_pSystemUI = nullptr;
	//个人
	PersionUI * m_pPersion = nullptr;
	//团队
	TeamUI * m_pTeamUI = nullptr;
	//项目
	ProjectListUI * m_pProject = nullptr;
	//笔记
	NoteUI * m_pNoteUI = nullptr;

    Ui::ProjectMainWindowClass ui;
};
