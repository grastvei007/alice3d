#include "mainwindow.h"
#include <QDockWidget>

MainWindow::MainWindow(alice::RenderDevice &renderDevice, QWidget *parent)
    : renderDevice_(renderDevice),
    QMainWindow{parent}
{
    renderWidget_ = std::make_unique<RenderWidget>(renderDevice_, this);
    setCentralWidget(renderWidget_.get());

    // just add something as a test.
    QDockWidget *dw = new QDockWidget(this);
    dw->setSizeIncrement(100, 100);
    addDockWidget(Qt::DockWidgetArea::RightDockWidgetArea, dw);
    dw->show();
}
