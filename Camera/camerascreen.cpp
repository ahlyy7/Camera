#include "ui_camerascreen.h"
#include "camerascreen.h"
#include "ui_camerascreentoolbox.h"
#include <qevent.h>
#include <QTimer>

void CameraScreen::initialize()
{
	initializeToolBox();
}

void CameraScreen::initializeToolBox()
{
	toolBoxWidget = new QWidget(this);
	toolBox->setupUi(toolBoxWidget);
	toolBoxWidget->setWindowFlag(Qt::Dialog);
	toolBoxWidget->setWindowFlag(Qt::FramelessWindowHint);
	toolBoxWidget->setWindowFlag(Qt::WindowDoesNotAcceptFocus);

	toolBox->fullscreen->setDefaultAction(ui->fullscreenAction);
	this->addAction(ui->fullscreenAction);

	connect(ui->fullscreenAction, &QAction::triggered, this, &CameraScreen::fullScreenChange);

	auto timer = new QTimer(this);
	timer->setInterval(20);
	timer->setTimerType(Qt::CoarseTimer);
	connect(timer, &QTimer::timeout, [this]()
		{
			toolBoxWidgetPaintEvent();
		});

	timer->start();
}

void CameraScreen::toolBoxWidgetPaintEvent()
{
	auto size = toolBoxWidget->size();

	auto [x, y] = this->size() - size;

	auto pos = this->mapToGlobal(QPoint(x, y));

	toolBoxWidget->setGeometry({ pos, size });
	this->setMinimumSize(size);
}

void CameraScreen::showEvent(QShowEvent* event)
{
	toolBoxWidget->show();
	toolBoxWidget->setEnabled(true);

	event->accept();
}

void CameraScreen::hideEvent(QHideEvent* event)
{
	toolBoxWidget->hide();
	toolBoxWidget->setEnabled(false);

	event->accept();
}

CameraScreen::CameraScreen(QWidget *parent)
	: QWidget(parent)
	, ui(new Ui::CameraScreenClass())
	, toolBox(new Ui::CameraScreenToolBox())
{
	ui->setupUi(this);

	initialize();
}

CameraScreen::~CameraScreen()
{
	delete ui;
	delete toolBox;
}

QVideoWidget* CameraScreen::cameraScreen() const
{
	return ui->videoWidget;
}

void CameraScreen::fullScreenChange()
{
	auto full = isFullScreen();

	QIcon icon;

	if (full)
	{
		setWindowFlag(Qt::Window, false);
		show();
		toolBoxWidget->setWindowFlag(Qt::WindowStaysOnTopHint, false);
		toolBoxWidget->show();

		icon.addFile(":/MainWindow/NrkFullscreen.svg");
	}
	else
	{
		toolBoxWidget->setWindowFlag(Qt::WindowStaysOnTopHint, true);
		setWindowFlag(Qt::Window, true);
		showFullScreen();

		icon.addFile(":/MainWindow/NrkFullscreenActive.svg");
	}

	ui->fullscreenAction->setIcon(icon);

	emit fullScreenChanged(!full);
}

