#include "NoteCatalogDlg.h"
#include <QMessageBox>

NoteCatalogDlg::NoteCatalogDlg(QWidget * parent, bool bMaxWindw, bool MoveforParent, Qt::WindowFlags f)
	: WnDialog(parent, bMaxWindw, MoveforParent, f)
{
	ui.setupUi(this);
}

NoteCatalogDlg::~NoteCatalogDlg()
{
}

QString NoteCatalogDlg::getTitleName()
{
	return ui.le_Name->text();
}

void NoteCatalogDlg::on_btn_Save_clicked()
{
	done(QMessageBox::Ok);
}

void NoteCatalogDlg::on_btn_Camcle_clicked()
{
	ui.le_Name->setText("");
	this->reject();
}
