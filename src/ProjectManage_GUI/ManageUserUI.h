#pragma once

#include <QWidget>
#include "ui_ManageUserUI.h"

class ManageUserUI : public QWidget
{
	Q_OBJECT

public:
	ManageUserUI(QWidget *parent = Q_NULLPTR);
	~ManageUserUI();

private:
	Ui::ManageUserUI ui;
};
