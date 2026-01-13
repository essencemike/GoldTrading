#ifndef STATISTICSPANEL_H
#define STATISTICSPANEL_H

#include "src/mt5/mt5connector.h"
#include "src/mt5/types.h"
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QStandardItemModel>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>

class StatisticsPanel : public QWidget {
  Q_OBJECT

public:
  explicit StatisticsPanel(QWidget *parent = nullptr);
  ~StatisticsPanel() override;

  // 初始化面板
  void initialize();

  // 设置MT5连接
  void setMT5Connector(MT5Connector *connector);

  // 更新统计数据
  void updateStatistics();

  // 更新账户信息
  void updateAccountInfo(const MT5::AccountInfo &info);

private slots:
  // 刷新统计数据
  void onRefreshButtonClicked();

private:
  // 初始化UI组件
  void initUI();

  // 初始化信号连接
  void initConnections();

  // 计算当日统计数据
  void calculateDailyStats();

  // 加载当日交易记录
  void loadDailyTradeRecords();

private:
  // UI组件
  QVBoxLayout *m_mainLayout;

  // 账户信息组
  QGroupBox *m_accountInfoGroup;
  QLabel *m_balanceLabel;
  QLabel *m_equityLabel;
  QLabel *m_marginLabel;
  QLabel *m_freeMarginLabel;
  QLabel *m_marginLevelLabel;

  // 当日统计组
  QGroupBox *m_dailyStatsGroup;
  QLabel *m_totalTradesLabel;
  QLabel *m_winTradesLabel;
  QLabel *m_loseTradesLabel;
  QLabel *m_winRateLabel;
  QLabel *m_totalProfitLabel;
  QLabel *m_avgProfitLabel;
  QLabel *m_maxWinLabel;
  QLabel *m_maxLoseLabel;

  // 刷新按钮
  QPushButton *m_refreshButton;

  // MT5连接
  MT5Connector *m_mt5Connector;

  // 当前账户信息
  MT5::AccountInfo m_currentAccountInfo;
};

#endif // STATISTICSPANEL_H
