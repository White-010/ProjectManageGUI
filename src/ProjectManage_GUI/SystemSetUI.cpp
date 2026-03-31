#include "SystemSetUI.h"
#include "Messagebox.h"

SystemSetUI::SystemSetUI(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	ui.tabWidget->removeTab(2);
}

SystemSetUI::~SystemSetUI()
{
}

//退出账号
void SystemSetUI::on_btn_QuitUser_clicked()
{
	if (QMessageBox::Ok == Messagebox::information("提示", QString("是否当前账号"), false))
	{
		emit sendQuitUser();
	}
}
