#include <QApplication>
#include "src/ui/mainwindow.h"
#include "src/core/application.h"

int main(int argc, char *argv[])
{
    // 创建Qt应用程序
    QApplication a(argc, argv);
    
    // 设置应用程序信息
    a.setApplicationName("London Gold Trading Software");
    a.setApplicationVersion("1.0.0");
    a.setOrganizationName("Gold Trading Platform");
    a.setOrganizationDomain("goldtrading.example.com");
    
    // 设置应用程序图标
    QIcon appIcon("/Users/imike/code/trae-demo/ea/resources/app_icon.svg");
    a.setWindowIcon(appIcon);
    
    // 初始化核心应用程序
    Application::getInstance()->initialize();
    
    // 创建主窗口
    MainWindow w;
    w.setWindowTitle("London Gold (XAU/USD) Trading Platform");
    w.show();
    
    // 运行应用程序
    return a.exec();
}
