#ifndef QUICKOPERATIONPANEL_H
#define QUICKOPERATIONPANEL_H

#include "src/mt5/mt5connector.h"
#include "src/mt5/types.h"
#include <QComboBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

class QuickOperationPanel : public QWidget {
  Q_OBJECT

public:
  explicit QuickOperationPanel(QWidget *parent = nullptr);
  ~QuickOperationPanel() override;

  // 初始化面板
  void initialize();

  // 设置MT5连接
  void setMT5Connector(MT5Connector *connector);

  // 更新市场数据
  void updateMarketData(const MT5::MarketData &data);

  // 更新账户信息
  void updateAccountInfo(const MT5::AccountInfo &info);

signals:
  // 挂单请求信号
  void pendingOrderRequested();

  // 订单执行结果信号
  void orderExecuted(bool success, const QString &message);

private slots:
  // 开仓按钮槽
  void onBuyButtonClicked();
  void onSellButtonClicked();

  // 平仓按钮槽
  void onCloseAllButtonClicked();
  void onCloseBuyButtonClicked();
  void onCloseSellButtonClicked();

  // 挂单按钮槽
  void onPendingOrderButtonClicked();

private:
  // 初始化UI组件
  void initUI();

  // 初始化信号连接
  void initConnections();

  // 执行交易操作（异步）
  void executeTrade(const QString &symbol, MT5::Direction direction,
                    double volume, double stopLoss = 0, double takeProfit = 0);

  // 执行平仓操作（异步）
  void executeClose(const QString &ticket, double volume = 0);

  // 执行平仓所有操作（异步）
  void executeCloseAll();

private:
  // UI组件
  QVBoxLayout *m_mainLayout;

  // 行情信息组
  QGroupBox *m_marketInfoGroup;
  QLabel *m_symbolLabel;
  QLabel *m_bidLabel;
  QLabel *m_askLabel;
  QLabel *m_spreadLabel;

  QComboBox *m_symbolComboBox;
  QComboBox *m_volumeComboBox;
  QLineEdit *m_stopLossEdit;
  QLineEdit *m_takeProfitEdit;
  QPushButton *m_buyButton;
  QPushButton *m_sellButton;

  QPushButton *m_closeAllButton;
  QPushButton *m_closeBuyButton;
  QPushButton *m_closeSellButton;

  QPushButton *m_pendingOrderButton;

  // MT5连接
  MT5Connector *m_mt5Connector;

  // 当前市场数据
  MT5::MarketData m_currentMarketData;

  // 当前账户信息
  MT5::AccountInfo m_currentAccountInfo;
};

#endif // QUICKOPERATIONPANEL_H
