#include <QApplication>
#include "mainwindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);   // starts the Qt application
    MainWindow w;                   // our window
    w.show();                       // shows it
    return app.exec();              // keeps the program running until the window is closed
}
