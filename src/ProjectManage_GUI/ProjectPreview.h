#pragma once

#include <QWidget>
#include "ui_ProjectPreview.h"
#include "ShareHeader.h"

class ProjectPreview : public QWidget
{
	Q_OBJECT

public:
	ProjectPreview(QWidget *parent = Q_NULLPTR);
	~ProjectPreview();

	void setProjectInfo(ProjectInfo);
	void setDefaultStyle();
	void setCheckStyle();
	inline const ProjectInfo & getProjectInfo() const 
	{
		return m_ProjectInfo;
	}

protected:
	void mousePressEvent(QMouseEvent *event);
	void mouseDoubleClickEvent(QMouseEvent *event);

signals:
	void sendMouseClicked();
	void sendMouseDoubleClicked(const ProjectInfo &);

private:
	bool m_bCheckState = false;
	int m_nMouseClickTime = 0;
	ProjectInfo m_ProjectInfo;
	Ui::ProjectPreview ui;
};
