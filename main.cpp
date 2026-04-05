// ============== main.cpp ==============
#include "mainwindow.h"
#include <QApplication>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Deadline记事本");
    app.setOrganizationName("DevStudio");
    
    // 设置全局字体稍微美观
    QFont font("Microsoft YaHei", 9);
    app.setFont(font);
    
    MainWindow w;
    w.show();
    return app.exec();
}