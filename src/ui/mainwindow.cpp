#include "mainwindow.h"
#include <QApplication>
#include <QHBoxLayout>
#include "logindialog.h"
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_quickOperationPanel(nullptr),
      m_statisticsPanel(nullptr), m_positionPanel(nullptr),
      m_pendingOrderDialog(nullptr), m_mt5Connector(nullptr),
      m_loginAction(nullptr), m_logoutAction(nullptr), m_aboutAction(nullptr) {

  initUI();
  initMenu();
  initConnections();
}

void MainWindow::on_actionLogin_triggered() {
  // 创建并显示登录对话框
  LoginDialog loginDialog(this);
  
  // 如果用户点击登录按钮
  if (loginDialog.exec() == QDialog::Accepted) {
    // 获取登录信息
    QString server = loginDialog.server();
    int account = loginDialog.account();
    QString password = loginDialog.password();
    bool isDemo = loginDialog.isDemo();
    
    // 如果有MT5连接，尝试登录
    if (m_mt5Connector) {
      // 执行登录操作
      bool success = m_mt5Connector->connectToServer(server, account, password, isDemo);
      
      if (success) {
        QMessageBox::information(this, "登录成功", "MT5连接成功");
        m_loginAction->setEnabled(false);
        m_logoutAction->setEnabled(true);
        
        // 更新账户信息
        updateAccountInfo();
        
        // 更新统计数据
        if (m_statisticsPanel) {
          m_statisticsPanel->updateStatistics();
        }
        
        // 更新持仓信息
        if (m_positionPanel) {
          m_positionPanel->updatePositions(m_mt5Connector->getPositions());
        }
        
        // 更新快捷操作面板的市场数据
        if (m_quickOperationPanel) {
          m_quickOperationPanel->updateMarketData(m_mt5Connector->getMarketData("XAUUSD"));
        }
      } else {
        QMessageBox::warning(this, "登录失败", "MT5连接失败，请检查登录信息");
      }
    }
  }
}

void MainWindow::updateAccountInfo() {
  if (m_mt5Connector && m_mt5Connector->isConnected()) {
    // 更新状态栏账户信息
    QLabel *accountLabel = findChild<QLabel *>("accountLabel");
    if (accountLabel) {
      accountLabel->setText(
          QString(tr("账户：%1")).arg(m_mt5Connector->getAccountInfo().accountNumber));
    }
    
    // 更新统计面板的账户信息
    if (m_statisticsPanel) {
      m_statisticsPanel->updateAccountInfo(m_mt5Connector->getAccountInfo());
    }
  }
}

MainWindow::~MainWindow() {}

void MainWindow::initialize() {
  if (m_quickOperationPanel)
    m_quickOperationPanel->initialize();

  if (m_statisticsPanel)
    m_statisticsPanel->initialize();

  if (m_positionPanel)
    m_positionPanel->initialize();

  updateStatusBar();
}

void MainWindow::setMT5Connector(MT5Connector *connector) {
  m_mt5Connector = connector;

  if (m_quickOperationPanel)
    m_quickOperationPanel->setMT5Connector(connector);

  if (m_statisticsPanel)
    m_statisticsPanel->setMT5Connector(connector);

  if (m_positionPanel)
    m_positionPanel->setMT5Connector(connector);

  if (m_pendingOrderDialog)
    m_pendingOrderDialog->setMT5Connector(connector);

  if (connector) {
    connect(connector, &MT5Connector::connected, this,
            &MainWindow::onMT5Connected);
    connect(connector, &MT5Connector::disconnected, this,
            &MainWindow::onMT5Disconnected);
    connect(connector, &MT5Connector::marketDataUpdated, this,
            &MainWindow::onMarketDataUpdated);
  }
}

void MainWindow::initUI() {
  // 设置应用程序全局样式
  qApp->setStyleSheet(
      "* { font-family: 'Microsoft YaHei', sans-serif; font-size: 14px; } "
      "QMainWindow { background-color: #f5f5f5; } "
      "QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; "
      "border-radius: 6px; padding: 10px; margin-bottom: 10px; background-color: white; } "
      "QLabel { color: #333; } "
      "QPushButton { border-radius: 4px; padding: 8px 15px; font-weight: bold; "
      "border: none; color: white; } "
      "QPushButton:hover { opacity: 0.9; } "
      "QComboBox, QLineEdit { border: 1px solid #ddd; border-radius: 4px; "
      "padding: 5px; background-color: white; } "
      "QTableView { border: 1px solid #ddd; border-radius: 4px; "
      "background-color: white; } "
      "QSplitter::handle { background-color: #eee; } "
      "QSplitter::handle:hover { background-color: #ddd; } "
      "QStatusBar { background-color: white; border-top: 1px solid #ddd; } "
  );

  // 设置窗口标题和大小
  setWindowTitle(tr("伦敦金期货交易系统"));
  setMinimumSize(1200, 800);

  // 创建中央窗口部件和主布局
  QWidget *centralWidget = new QWidget(this);
  setCentralWidget(centralWidget);
  QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

  // 创建左侧快捷操作面板
  m_quickOperationPanel = new QuickOperationPanel(this);

  // 创建右侧统计和智能分析区（垂直布局）
  QVBoxLayout *rightLayout = new QVBoxLayout();
  m_statisticsPanel = new StatisticsPanel(this);
  rightLayout->addWidget(m_statisticsPanel);

  // 创建智能分析面板（与当日统计保持完全相同的样式和宽度）
  QGroupBox *analysisPanel = new QGroupBox("智能分析");
  analysisPanel->setStyleSheet(
      "QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; "
      "border-radius: 4px; padding: 10px; background-color: white; }");
  QVBoxLayout *analysisLayout = new QVBoxLayout(analysisPanel);
  analysisLayout->setSpacing(10);
  analysisLayout->setContentsMargins(0, 0, 0, 0);

  // 智能分析内容（占位）
  QLabel *analysisContent =
      new QLabel("市场趋势：震荡上行\n支撑位：1900.00\n阻力位：1950."
                    "00\n建议：回调做多");
  analysisContent->setStyleSheet("font-size: 14px; line-height: 1.6; color: #333;");
  analysisContent->setWordWrap(true);
  analysisLayout->addWidget(analysisContent);

  // 确保智能分析面板与当日统计面板对齐
  rightLayout->addWidget(analysisPanel);
  rightLayout->setStretch(0, 1);
  rightLayout->setStretch(1, 1);

  // 创建右侧容器
  QWidget *rightContainer = new QWidget(this);
  rightContainer->setLayout(rightLayout);

  // 创建左侧和右侧的分割器
  QSplitter *mainSplitter = new QSplitter(Qt::Horizontal, this);
  mainSplitter->addWidget(m_quickOperationPanel);
  mainSplitter->addWidget(rightContainer);
  mainSplitter->setSizes({400, 800}); // 设置初始大小比例

  // 创建底部持仓信息面板
  m_positionPanel = new PositionPanel(this);

  // 创建垂直分割器，包含主分割器和持仓面板
  QSplitter *verticalSplitter = new QSplitter(Qt::Vertical, this);
  verticalSplitter->addWidget(mainSplitter);
  verticalSplitter->addWidget(m_positionPanel);
  verticalSplitter->setSizes({600, 200}); // 设置初始大小比例

  mainLayout->addWidget(verticalSplitter);

  // 创建挂单对话框
  m_pendingOrderDialog = new PendingOrderDialog(this);

  // 更新状态栏
  updateStatusBar();
}

void MainWindow::initMenu() {
  // 创建菜单
  QMenu *fileMenu = menuBar()->addMenu(tr("文件"));
  QMenu *tradeMenu = menuBar()->addMenu(tr("交易"));
  QMenu *helpMenu = menuBar()->addMenu(tr("帮助"));

  // 文件菜单
  m_loginAction = fileMenu->addAction(tr("登录"));
  m_loginAction->setObjectName("actionLogin");

  m_logoutAction = fileMenu->addAction(tr("登出"));
  m_logoutAction->setObjectName("actionLogout");
  m_logoutAction->setEnabled(false);

  fileMenu->addSeparator();

  QAction *exitAction = fileMenu->addAction(tr("退出"));
  connect(exitAction, &QAction::triggered, this, &QMainWindow::close);

  // 交易菜单
  QAction *pendingOrderAction = tradeMenu->addAction(tr("挂单"));
  connect(pendingOrderAction, &QAction::triggered, this,
          &MainWindow::onPendingOrderRequested);

  // 帮助菜单
  m_aboutAction = helpMenu->addAction(tr("关于"));
  m_aboutAction->setObjectName("actionAbout");
}

void MainWindow::initConnections() {
  // 连接菜单槽
  connect(m_loginAction, &QAction::triggered, this,
          &MainWindow::on_actionLogin_triggered);
  connect(m_logoutAction, &QAction::triggered, this,
          &MainWindow::on_actionLogout_triggered);
  connect(m_aboutAction, &QAction::triggered, this,
          &MainWindow::on_actionAbout_triggered);

  // 连接快捷操作面板信号
  if (m_quickOperationPanel) {
    connect(m_quickOperationPanel, &QuickOperationPanel::pendingOrderRequested,
            this, &MainWindow::onPendingOrderRequested);
  }
}

void MainWindow::updateStatusBar() {
  statusBar()->clearMessage();

  QLabel *connectionLabel = new QLabel(tr("连接状态：未连接"), this);
  connectionLabel->setObjectName("connectionLabel");
  connectionLabel->setStyleSheet("color: red;");
  statusBar()->addPermanentWidget(connectionLabel);

  QLabel *accountLabel = new QLabel(tr("账户：未登录"), this);
  accountLabel->setObjectName("accountLabel");
  statusBar()->addPermanentWidget(accountLabel);

  QLabel *symbolLabel = new QLabel(tr("当前品种：XAUUSD"), this);
  symbolLabel->setObjectName("symbolLabel");
  statusBar()->addPermanentWidget(symbolLabel);
}

void MainWindow::onMT5Connected() {
  QLabel *connectionLabel = findChild<QLabel *>("connectionLabel");
  if (connectionLabel) {
    connectionLabel->setText(tr("连接状态：已连接"));
    connectionLabel->setStyleSheet("color: green;");
  }

  QLabel *accountLabel = findChild<QLabel *>("accountLabel");
  if (accountLabel && m_mt5Connector) {
    accountLabel->setText(
        QString(tr("账户：%1"))
            .arg(m_mt5Connector->getAccountInfo().accountNumber));
  }

  if (m_loginAction)
    m_loginAction->setEnabled(false);
  if (m_logoutAction)
    m_logoutAction->setEnabled(true);

  initialize();
}

void MainWindow::onMT5Disconnected() {
  QLabel *connectionLabel = findChild<QLabel *>("connectionLabel");
  if (connectionLabel) {
    connectionLabel->setText(tr("连接状态：未连接"));
    connectionLabel->setStyleSheet("color: red;");
  }

  QLabel *accountLabel = findChild<QLabel *>("accountLabel");
  if (accountLabel) {
    accountLabel->setText(tr("账户：未登录"));
  }

  if (m_loginAction)
    m_loginAction->setEnabled(true);
  if (m_logoutAction)
    m_logoutAction->setEnabled(false);
}



void MainWindow::on_actionLogout_triggered() {
  // 发射登出信号
  emit logoutRequested();
}

void MainWindow::on_actionAbout_triggered() {
  QMessageBox::about(
      this, tr("关于伦敦金期货交易系统"),
      tr("伦敦金期货交易系统 V1.0\n\n基于Qt和MT5 "
         "API开发的跨平台交易软件\n支持快捷交易、当日统计和智能分析功能。"));
}

void MainWindow::on_actionSettings_triggered() {
  QMessageBox::information(this, tr("设置"), tr("设置功能尚未实现"));
}

void MainWindow::onPendingOrderRequested() {
  if (m_pendingOrderDialog) {
    m_pendingOrderDialog->setMT5Connector(m_mt5Connector);
    m_pendingOrderDialog->show();
  }
}

void MainWindow::onMarketDataUpdated(const MT5::MarketData &data) {
  m_currentMarketData = data;

  // 更新状态栏中的品种信息
  QLabel *symbolLabel = findChild<QLabel *>("symbolLabel");
  if (symbolLabel) {
    symbolLabel->setText(QString(tr("当前品种：%1 买价：%2 卖价：%3"))
                             .arg(data.symbol)
                             .arg(data.bidPrice)
                             .arg(data.askPrice));
  }

  // 更新快捷操作面板中的行情数据
  if (m_quickOperationPanel) {
    m_quickOperationPanel->updateMarketData(data);
  }
}
