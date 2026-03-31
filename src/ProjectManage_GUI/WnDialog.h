#pragma once
#include <QDialog>

class WnDialog : public QDialog
{
	Q_OBJECT

public:
	WnDialog(QWidget * parent = nullptr, bool bMaxWindow = false,bool nMove = false, Qt::WindowFlags f = Qt::WindowFlags());
	~WnDialog();

	void setMoveforParent(bool MoveParent) { m_isMove = MoveParent; };

protected:
	virtual void mousePressEvent(QMouseEvent *event);
	virtual void mouseMoveEvent(QMouseEvent *event);
	virtual void mouseReleaseEvent(QMouseEvent *event);
	virtual void mouseDoubleClickEvent(QMouseEvent *event);
	virtual void keyPressEvent(QKeyEvent *);

	inline void setClickedY(int nY = 40) { m_nClickedY = nY; };

	bool m_isDraggingWindow = false;
	QPoint m_lastMousePos;
	bool m_bisMaxWindow = false;
private:
	bool m_isMove = false;
	int m_nClickedY;
};