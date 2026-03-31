#pragma once

#include <QWidget>
#include "ui_UserUI.h"

class UserUI : public QWidget
{
	Q_OBJECT

public:
	UserUI(QWidget *parent = Q_NULLPTR);
	~UserUI();

private:
	Ui::UserUI ui;
};
