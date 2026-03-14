#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setOrganizationName("MegaTools");
    a.setApplicationName("MegaTools");

    MainWindow w;
    w.show();
    return a.exec();
}
