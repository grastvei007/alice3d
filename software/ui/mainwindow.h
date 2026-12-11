#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <memory>
#include <QMainWindow>
#include "renderwidget.h"


namespace alice{
class RenderDevice;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(alice::RenderDevice &renderDevice, QWidget *parent = nullptr);

signals:

private:
    alice::RenderDevice &renderDevice_;

    std::unique_ptr<RenderWidget> renderWidget_;
};

#endif // MAINWINDOW_H
