#pragma once

#include "ui_NoteCatalogDlg.h"
#include "WnDialog.h"

class NoteCatalogDlg : public WnDialog
{
	Q_OBJECT

public:
	NoteCatalogDlg(QWidget * parent = nullptr, bool bMaxWindow = false, bool isMove = false, Qt::WindowFlags f = Qt::WindowFlags());
	~NoteCatalogDlg();

	QString getTitleName();

private slots: 
	void on_btn_Save_clicked();
	void on_btn_Camcle_clicked();

private:
	Ui::NoteCatalogDlg ui;
};
