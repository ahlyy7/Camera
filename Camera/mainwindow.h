#pragma once

#ifndef _MAINWINDOW_H_
#define _MAINWINDOW_H_

#include <QtWidgets/QMainWindow>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindowClass; };
QT_END_NAMESPACE

class QCamera;
class QCameraDevice;

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    std::unique_ptr<QCamera> currentCamera;

    void initialize();
    void initializeCameraBox();
    void initializeCameraSwitch();

    void resetCameraList();

    void setCurrentCamera(const QCameraDevice& cameraDevice);
    void setCameraActive(bool active);

protected:
    virtual bool eventFilter(QObject* watched, QEvent* event) override;

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void currentCameraItemChanged(int index);
    void cameraSwitchChanged(bool isOpen);

private:
    Ui::MainWindowClass* ui;
};

#endif // !_MAINWINDOW_H_
