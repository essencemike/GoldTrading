#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QAction>
#include "src/ui/quickoperationpanel.h"
#include "src/ui/statisticspanel.h"
#include "src/ui/positionpanel.h"
#include "src/ui/pendingorderdialog.h"
#include "src/mt5/mt5connector.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    
    // 初始化界面
    void initialize();
    
    // 设置MT5连接
    void setMT5Connector(MT5Connector* connector);

signals:
    // 登录信号
    void loginRequested(const QString& server, int account, const QString& password, bool isDemo);
    
    // 登出信号
    void logoutRequested();

private slots:
    // 连接状态变化槽
    void onMT5Connected();
    void onMT5Disconnected();
    
    // 菜单槽
    void on_actionLogin_triggered();
    void on_actionLogout_triggered();
    void on_actionSettings_triggered();
    void on_actionAbout_triggered();
    
    // 挂单操作槽
    void onPendingOrderRequested();
    
    // 行情更新槽
    void onMarketDataUpdated(const MT5::MarketData& data);

private:
    // 初始化UI组件
    void initUI();
    
    // 初始化菜单
    void initMenu();
    
    // 初始化信号连接
    void initConnections();
    
    // 更新状态栏
    void updateStatusBar();
    
    // 更新账户信息
    void updateAccountInfo();
    
    // 子面板
    QuickOperationPanel* m_quickOperationPanel;
    StatisticsPanel* m_statisticsPanel;
    PositionPanel* m_positionPanel;
    
    // 对话框
    PendingOrderDialog* m_pendingOrderDialog;
    
    // MT5连接
    MT5Connector* m_mt5Connector;
    
    // 当前行情数据
    MT5::MarketData m_currentMarketData;
    
    // 菜单动作
    QAction* m_loginAction;
    QAction* m_logoutAction;
    QAction* m_aboutAction;
};

#endif // MAINWINDOW_H
