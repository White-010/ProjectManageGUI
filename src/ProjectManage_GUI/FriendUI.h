#pragma once

#include <QWidget>
#include "ui_FriendUI.h"

class FriendUI : public QWidget
{
	Q_OBJECT

public:
	FriendUI(QWidget *parent = Q_NULLPTR);
	~FriendUI();

private:
	Ui::FriendUI ui;
};
