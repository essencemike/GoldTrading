#include "statisticspanel.h"
#include <QDateTime>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>

StatisticsPanel::StatisticsPanel(QWidget *parent)
    : QWidget(parent), m_mt5Connector(nullptr) {
  initUI();
  initConnections();
}

StatisticsPanel::~StatisticsPanel() {}

void StatisticsPanel::initialize() {
  // 初始化统计数据
  updateStatistics();

  // 如果有MT5连接，更新账户信息
  if (m_mt5Connector) {
    updateAccountInfo(m_mt5Connector->getAccountInfo());
  }
}

void StatisticsPanel::setMT5Connector(MT5Connector *connector) {
  m_mt5Connector = connector;
}

void StatisticsPanel::updateStatistics() {
  // 计算当日统计数据
  calculateDailyStats();
}

void StatisticsPanel::updateAccountInfo(const MT5::AccountInfo &info) {
  m_currentAccountInfo = info;

  // 更新账户信息
  m_balanceLabel->setText(QString("余额：%1").arg(info.balance, 0, 'f', 2));
  m_equityLabel->setText(QString("净值：%1").arg(info.equity, 0, 'f', 2));
  m_marginLabel->setText(
      QString("已用保证金：%1").arg(info.marginUsed, 0, 'f', 2));
  m_freeMarginLabel->setText(
      QString("可用保证金：%1").arg(info.freeMargin, 0, 'f', 2));
  m_marginLevelLabel->setText(
      QString("保证金比例：%1%").arg(info.marginLevel, 0, 'f', 2));
}

void StatisticsPanel::onRefreshButtonClicked() { updateStatistics(); }

void StatisticsPanel::initUI() {
  // 设置面板样式和固定宽度，确保与智能分析面板一致
  this->setStyleSheet("QWidget { background-color: #ffffff; border: none; }");

  // 创建主布局
  m_mainLayout = new QVBoxLayout();
  this->setLayout(m_mainLayout);
  m_mainLayout->setSpacing(15); // 增加模块间的垂直间距
  m_mainLayout->setContentsMargins(0, 0, 0, 0);

  // 创建账户信息组（增加高度，确保标题可见）
  m_accountInfoGroup = new QGroupBox("账户信息");
  m_accountInfoGroup->setStyleSheet(
      "QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; "
      "border-radius: 4px; padding: 15px 10px 15px 10px; margin: 0px; "
      "background-color: white; "
      "subcontrol-origin: margin; "
      "subcontrol-position: top left; }" // 确保标题位置正确
  );

  QGridLayout *accountLayout = new QGridLayout(m_accountInfoGroup);
  accountLayout->setSpacing(15);                 // 适当增加垂直间距
  accountLayout->setContentsMargins(0, 5, 0, 5); // 增加内部边距

  m_balanceLabel = new QLabel("余额：0.00");
  m_equityLabel = new QLabel("净值：0.00");
  m_marginLabel = new QLabel("已用保证金：0.00");
  m_freeMarginLabel = new QLabel("可用保证金：0.00");
  m_marginLevelLabel = new QLabel("保证金比例：0.00%");

  // 设置所有标签的字体大小为14px，与行情信息模块一致
  QFont normalFont = m_balanceLabel->font();
  normalFont.setPointSize(14);
  m_balanceLabel->setFont(normalFont);
  m_equityLabel->setFont(normalFont);
  m_marginLabel->setFont(normalFont);
  m_freeMarginLabel->setFont(normalFont);
  m_marginLevelLabel->setFont(normalFont);

  // 2行布局，合理安排内容
  accountLayout->addWidget(m_balanceLabel, 0, 0);
  accountLayout->addWidget(m_equityLabel, 0, 1);
  accountLayout->addWidget(m_marginLabel, 1, 0);
  accountLayout->addWidget(m_freeMarginLabel, 1, 1);
  accountLayout->addWidget(m_marginLevelLabel, 1, 2);
  accountLayout->setColumnStretch(2, 1); // 让最后一列自动拉伸，保持对齐

  // 增加固定高度，确保标题和内容都能完整显示
  m_accountInfoGroup->setFixedHeight(100);

  m_mainLayout->addWidget(m_accountInfoGroup);

  // 创建当日统计组
  m_dailyStatsGroup = new QGroupBox("当日统计");
  m_dailyStatsGroup->setStyleSheet(
      "QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; "
      "border-radius: 4px; padding: 10px; }");

  // 创建当日统计的主布局（垂直布局）
  QVBoxLayout *dailyStatsMainLayout = new QVBoxLayout(m_dailyStatsGroup);
  dailyStatsMainLayout->setSpacing(10);
  dailyStatsMainLayout->setContentsMargins(0, 0, 0, 0);

  // 创建标题和刷新按钮的水平布局
  QHBoxLayout *titleLayout = new QHBoxLayout();
  titleLayout->addStretch(); // 左侧空白拉伸，将按钮推到右侧

  // 创建刷新按钮
  m_refreshButton = new QPushButton("刷新统计");
  m_refreshButton->setStyleSheet(
      "QPushButton { background-color: #2196F3; color: white; font-size: 12px; "
      "padding: 6px 12px; border-radius: 4px; } QPushButton:hover { "
      "background-color: #1976D2; } ");
  titleLayout->addWidget(m_refreshButton);
  dailyStatsMainLayout->addLayout(titleLayout);

  // 创建统计数据的网格布局
  QGridLayout *statsLayout = new QGridLayout();
  statsLayout->setSpacing(10);

  // 创建标签
  QLabel *totalTradesTitle = new QLabel("总交易笔数：");
  QLabel *winTradesTitle = new QLabel("盈利笔数：");
  QLabel *loseTradesTitle = new QLabel("亏损笔数：");
  QLabel *winRateTitle = new QLabel("胜率：");
  QLabel *totalProfitTitle = new QLabel("总盈亏：");
  QLabel *avgProfitTitle = new QLabel("平均盈亏：");
  QLabel *maxWinTitle = new QLabel("最大盈利：");
  QLabel *maxLoseTitle = new QLabel("最大亏损：");

  m_totalTradesLabel = new QLabel("0");
  m_winTradesLabel = new QLabel("0");
  m_loseTradesLabel = new QLabel("0");
  m_winRateLabel = new QLabel("0.00%");
  m_totalProfitLabel = new QLabel("0.00");
  m_avgProfitLabel = new QLabel("0.00");
  m_maxWinLabel = new QLabel("0.00");
  m_maxLoseLabel = new QLabel("0.00");

  // 设置为只读
  totalTradesTitle->setStyleSheet("font-weight: bold;");
  winTradesTitle->setStyleSheet("font-weight: bold;");
  loseTradesTitle->setStyleSheet("font-weight: bold;");
  winRateTitle->setStyleSheet("font-weight: bold;");
  totalProfitTitle->setStyleSheet("font-weight: bold;");
  avgProfitTitle->setStyleSheet("font-weight: bold;");
  maxWinTitle->setStyleSheet("font-weight: bold;");
  maxLoseTitle->setStyleSheet("font-weight: bold;");

  // 添加到布局
  statsLayout->addWidget(totalTradesTitle, 0, 0);
  statsLayout->addWidget(m_totalTradesLabel, 0, 1);
  statsLayout->addWidget(winTradesTitle, 1, 0);
  statsLayout->addWidget(m_winTradesLabel, 1, 1);
  statsLayout->addWidget(loseTradesTitle, 2, 0);
  statsLayout->addWidget(m_loseTradesLabel, 2, 1);
  statsLayout->addWidget(winRateTitle, 3, 0);
  statsLayout->addWidget(m_winRateLabel, 3, 1);
  statsLayout->addWidget(totalProfitTitle, 0, 2);
  statsLayout->addWidget(m_totalProfitLabel, 0, 3);
  statsLayout->addWidget(avgProfitTitle, 1, 2);
  statsLayout->addWidget(m_avgProfitLabel, 1, 3);
  statsLayout->addWidget(maxWinTitle, 2, 2);
  statsLayout->addWidget(m_maxWinLabel, 2, 3);
  statsLayout->addWidget(maxLoseTitle, 3, 2);
  statsLayout->addWidget(m_maxLoseLabel, 3, 3);

  // 将统计数据布局添加到当日统计的主布局
  dailyStatsMainLayout->addLayout(statsLayout);

  m_mainLayout->addWidget(m_dailyStatsGroup);

  // 设置伸缩
  m_mainLayout->addStretch();
}

void StatisticsPanel::initConnections() {
  // 连接刷新按钮信号
  connect(m_refreshButton, &QPushButton::clicked, this,
          &StatisticsPanel::onRefreshButtonClicked);
}

void StatisticsPanel::calculateDailyStats() {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    // 使用模拟数据
    int totalTrades = 0;
    int winTrades = 0;
    int loseTrades = 0;
    double totalProfit = 0;
    double avgProfit = 0;
    double maxWin = 0;
    double maxLose = 0;
    double winRate = 0;

    // 更新统计数据
    m_totalTradesLabel->setText(QString::number(totalTrades));
    m_winTradesLabel->setText(QString::number(winTrades));
    m_loseTradesLabel->setText(QString::number(loseTrades));
    m_winRateLabel->setText(QString::number(winRate, 'f', 2) + "%");
    m_totalProfitLabel->setText(QString::number(totalProfit, 'f', 2));
    m_totalProfitLabel->setStyleSheet("color: black;");
    m_avgProfitLabel->setText(QString::number(avgProfit, 'f', 2));
    m_maxWinLabel->setText(QString::number(maxWin, 'f', 2));
    m_maxLoseLabel->setText(QString::number(maxLose, 'f', 2));
    return;
  }

  // 从MT5加载今日交易记录
  QDateTime today = QDateTime::currentDateTime();
  QDateTime startOfDay = QDateTime(today.date(), QTime(0, 0, 0));
  QList<MT5::TradeRecord> records =
      m_mt5Connector->getTradeRecords(startOfDay, today);

  // 计算统计数据
  int totalTrades = records.size();
  int winTrades = 0;
  int loseTrades = 0;
  double totalProfit = 0;
  double maxWin = 0;
  double maxLose = 0;

  for (const auto &record : records) {
    // 交易记录默认都是已平仓的
    totalProfit += record.profit;

    if (record.profit > 0) {
      winTrades++;
      if (record.profit > maxWin)
        maxWin = record.profit;
    } else if (record.profit < 0) {
      loseTrades++;
      if (record.profit < maxLose)
        maxLose = record.profit;
    }
  }

  // 计算胜率
  double winRate = 0;
  if (totalTrades > 0)
    winRate = static_cast<double>(winTrades) / totalTrades * 100;

  // 计算平均盈亏
  double avgProfit = 0;
  if (totalTrades > 0)
    avgProfit = totalProfit / totalTrades;

  // 更新统计数据
  m_totalTradesLabel->setText(QString::number(totalTrades));
  m_winTradesLabel->setText(QString::number(winTrades));
  m_loseTradesLabel->setText(QString::number(loseTrades));
  m_winRateLabel->setText(QString::number(winRate, 'f', 2) + "%");

  // 设置盈亏颜色
  m_totalProfitLabel->setText(QString::number(totalProfit, 'f', 2));
  if (totalProfit > 0)
    m_totalProfitLabel->setStyleSheet("color: green;");
  else if (totalProfit < 0)
    m_totalProfitLabel->setStyleSheet("color: red;");
  else
    m_totalProfitLabel->setStyleSheet("color: black;");

  m_avgProfitLabel->setText(QString::number(avgProfit, 'f', 2));
  m_maxWinLabel->setText(QString::number(maxWin, 'f', 2));
  m_maxLoseLabel->setText(QString::number(maxLose, 'f', 2));
}
