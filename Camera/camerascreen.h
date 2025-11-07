#pragma once

#ifndef _CAMERASCREEN_H_
#define _CAMERASCREEN_H_

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class CameraScreenClass; class CameraScreenToolBox; };
QT_END_NAMESPACE

class QVideoWidget;

class CameraScreen : public QWidget
{
	Q_OBJECT

private:
	QWidget* toolBoxWidget;

	void initialize();
	void initializeToolBox();

	void toolBoxWidgetPaintEvent();

protected:
	virtual void showEvent(QShowEvent* event) override;
	virtual void hideEvent(QHideEvent* event) override;

public:
	CameraScreen(QWidget* parent = nullptr);
	~CameraScreen();

	QVideoWidget* cameraScreen() const;

private slots:
	void fullScreenChange();

signals:
	void fullScreenChanged(bool fullScreen);

private:
	Ui::CameraScreenClass* ui;
	Ui::CameraScreenToolBox* toolBox;
};

#endif // !_CAMERASCREEN_H_
