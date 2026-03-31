#include "Messagebox.h"
#include <QDateTime>
#include <QMouseEvent>
#include <QDebug>

Messagebox::Messagebox(QWidget *parent)
: WnDialog(parent, false,true, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
	ui.setupUi(this);
	setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);

	ui.btn_ok->setFocus();
	ui.btn_cancel->hide();
	ui.btn_no->hide();
	m_nTimeID = 0; 
	m_ShowClock = QDateTime::currentDateTime().toSecsSinceEpoch();

	setAttribute(Qt::WA_TranslucentBackground, true);//设置窗口背景透明
}

Messagebox::~Messagebox()
{

}

int Messagebox::information(const QString& title_info,const QString& info, bool is_no_hidden /* = true */, bool is_cancel_hidden /* = true */, bool is_Auto_Close /*= false*/)
{
	qInfo() << info;
	Messagebox msgbox;
	
	msgbox.ui.lb_Title->setText(title_info);
	msgbox.ui.lb_Info->setText(info);
	//msgbox.ui.img->setPixmap(QPixmap(QString::fromUtf8(":/image/ok.png")));
	msgbox.ui.btn_cancel->setHidden(is_cancel_hidden);
	msgbox.ui.btn_no->setHidden(is_no_hidden);
	msgbox.ui.btn_ok->setFocus();
	if (is_Auto_Close)
	{
		QString strText = QString("确    定(%1)").arg(5);
		msgbox.ui.btn_ok->setText(strText);
		msgbox.startClostTimer();
	}
	return msgbox.exec();
}
int Messagebox::warning(const QString& title_info, const QString& info, bool is_no_hidden /* = true */, bool is_cancel_hidden /* = true */, bool is_Auto_Close /*= false*/)
{
	qWarning() << info;
	Messagebox msgbox;
	msgbox.ui.lb_Title->setText(title_info);
	msgbox.ui.lb_Info->setText(info);
	//msgbox.ui.img->setPixmap(QPixmap(QString::fromUtf8(":/image/warning.png")));
	msgbox.ui.btn_cancel->setHidden(is_cancel_hidden);
	msgbox.ui.btn_no->setHidden(is_no_hidden);
	msgbox.ui.btn_ok->setFocus();

	if (is_Auto_Close)
	{
		QString strText = QString("确    定(%1)").arg(5);
		msgbox.ui.btn_ok->setText(strText);
		msgbox.startClostTimer();
	}

	return msgbox.exec();
}
int Messagebox::error(const QString& title_info, const QString& info, bool is_no_hidden /* = true */, bool is_cancel_hidden /* = true */, bool is_Auto_Close /*= false*/)
{
	qCritical() << info;
	Messagebox msgbox;
	msgbox.ui.lb_Title->setText(title_info);
	msgbox.ui.lb_Info->setText(info);
	//msgbox.ui.img->setPixmap(QPixmap(QString::fromUtf8(":/image/error.png")));
	msgbox.ui.btn_cancel->setHidden(is_cancel_hidden);
	msgbox.ui.btn_no->setHidden(is_no_hidden);
	msgbox.ui.btn_ok->setFocus();

	if (is_Auto_Close)
	{
		QString strText = QString("确    定(%1)").arg(5);
		msgbox.ui.btn_ok->setText(strText);
		msgbox.startClostTimer();
	}

	return msgbox.exec();
}

int Messagebox::TipText(const QString& title_info, const QString& info, bool is_img_show,bool is_cancel_hide)
{
	qInfo() << info;
	Messagebox msgbox;
	msgbox.ui.lb_Title->setText(title_info);
	msgbox.ui.lb_Info->setText(info);
	msgbox.ui.lb_Info->setAlignment(Qt::AlignLeft);
	//msgbox.ui.img->setPixmap(QPixmap(QString::fromUtf8(":/image/ok.png")));
	//msgbox.ui.img->setVisible(is_img_show);		//添加是否需要显示图片 add linl 20190621
	msgbox.ui.btn_cancel->setHidden(is_cancel_hide);
	msgbox.ui.btn_no->setHidden(true);
	msgbox.ui.horizontalSpacer->changeSize(5, 5, QSizePolicy::Fixed, QSizePolicy::Fixed);
	msgbox.ui.btn_ok->setFocus();

	return msgbox.exec();
}

void Messagebox::startClostTimer()
{
	m_nTimeID = startTimer(1000);
}

void Messagebox::timerEvent(QTimerEvent *event)
{
	if (event->timerId() == m_nTimeID)
	{
		qint64 tClock = QDateTime::currentDateTime().toSecsSinceEpoch();
		if (tClock - m_ShowClock > 5)
		{
			killTimer(m_nTimeID);
			m_nTimeID = -1;
			done(QMessageBox::Ok);
			//reject();
		}
		else
		{
			QString strText = QString("确    定(%1)").arg(5 - (tClock - m_ShowClock));
			ui.btn_ok->setText(strText);
		}
	}
}

void Messagebox::on_btn_close_clicked()
{
	reject();
}

void Messagebox::on_btn_ok_clicked()
{
	done(QMessageBox::Ok);
}

void Messagebox::on_btn_no_clicked()
{
	done(QMessageBox::No);
}

void Messagebox::on_btn_cancel_clicked()
{
	reject();
}




