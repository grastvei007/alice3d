#ifndef APP_H
#define APP_H

#include <QApplication>
#include <renderdevice/RenderDevice.hpp>
#include <framework/bsp.h>
#include <framework/camera.h>
#include "../ui/mainwindow.h"
#include "player.h"

class App : public QApplication
{
    Q_OBJECT
public:
    explicit App(int argc, char *argv[]);

private:
    void LoadScene();

    alice::RenderDevice &renderDevice_ = *alice::RenderDevice::Instance(alice::RenderDeviceType::QT);
    MainWindow mainWindow_{renderDevice_};

    alice::Bsp bsp_;
    Player player_{renderDevice_.camera()};
};

#endif // APP_H
