#ifndef Messagebox_H
#define Messagebox_H

#include <QtWidgets/QDialog>
#include "ui_MessageBox.h"
#include <QMessageBox>
#include "WnDialog.h"
#include "ShareHeader.h"
#include "time.h"

class Messagebox : public WnDialog
{
	Q_OBJECT

public:
	Messagebox(QWidget *parent = 0);
	~Messagebox();
	static int information(const QString& title_info,const QString& info, bool is_no_hidden = true, bool is_cancel_hidden = true,bool is_Auto_Close = false);
	static int warning(const QString& title_info, const QString& info, bool is_no_hidden = true, bool is_cancel_hidden = true, bool is_Auto_Close = false);
	static int error(const QString& title_info, const QString& info, bool is_no_hidden = true, bool is_cancel_hidden = true, bool is_Auto_Close = false);

	//提示信息，左对齐，不显示图标。 add linl 20190621
	static int TipText(const QString& title_info, const QString& info, bool is_img_show = true,bool is_cancel_no = false);

	void startClostTimer();
protected:
	void timerEvent(QTimerEvent *event);
private slots:
	void on_btn_close_clicked();
	void on_btn_ok_clicked();
	void on_btn_cancel_clicked();
	void on_btn_no_clicked();

private:
	qint64 m_ShowClock;
	int m_nTimeID;

	Ui::Messagebox ui;
};

#endif // Messagebox_H
