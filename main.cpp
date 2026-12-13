#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    // Qt 6 always enables high-DPI scaling and high-DPI pixmaps, so the
    // Qt5-era AA_EnableHighDpiScaling / AA_UseHighDpiPixmaps attributes
    // are obsolete (and warn as deprecated).
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}