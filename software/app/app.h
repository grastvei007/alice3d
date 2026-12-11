#ifndef APP_H
#define APP_H

#include <QApplication>
#include <renderdevice/RenderDevice.hpp>
#include "../ui/mainwindow.h"

class App : public QApplication
{
    Q_OBJECT
public:
    explicit App(int argc, char *argv[]);

private:
    alice::RenderDevice &renderDevice_ = *alice::RenderDevice::Instance(alice::RenderDeviceType::QT);
    MainWindow mainWindow_{renderDevice_};
};

#endif // APP_H
