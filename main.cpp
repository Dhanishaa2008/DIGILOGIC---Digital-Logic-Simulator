#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("DIGI-LOGIC");
    app.setOrganizationName("DIGI-LOGIC Project");
    MainWindow window;
    window.show();
    return app.exec();
}
