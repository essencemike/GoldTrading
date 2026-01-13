#include "quickoperationpanel.h"
#include <QDoubleValidator>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>

QuickOperationPanel::QuickOperationPanel(QWidget *parent)
    : QWidget(parent), m_mt5Connector(nullptr) {
  initUI();
  initConnections();
}

QuickOperationPanel::~QuickOperationPanel() {}

void QuickOperationPanel::initialize() {
  // 初始化默认值
  m_symbolComboBox->setCurrentText("XAUUSD");
  m_volumeComboBox->setCurrentText("0.1");
  m_stopLossEdit->setText("0");
  m_takeProfitEdit->setText("0");

  // 如果有MT5连接，更新市场数据
  if (m_mt5Connector) {
    m_currentMarketData = m_mt5Connector->getMarketData("XAUUSD");
    updateMarketData(m_currentMarketData);
    updateAccountInfo(m_mt5Connector->getAccountInfo());
  }
}

void QuickOperationPanel::setMT5Connector(MT5Connector *connector) {
  m_mt5Connector = connector;
}

void QuickOperationPanel::updateMarketData(const MT5::MarketData &data) {
  m_currentMarketData = data;

  // 更新行情信息
  m_symbolLabel->setText(QString("品种：%1").arg(data.symbol));
  m_bidLabel->setText(QString("买价：%1").arg(data.bidPrice, 0, 'f', 2));
  m_askLabel->setText(QString("卖价：%1").arg(data.askPrice, 0, 'f', 2));
  double spread =
      (data.askPrice - data.bidPrice) * 10000; // 计算点差（假设4位小数）
  m_spreadLabel->setText(QString("点差：%1").arg(spread, 0, 'f', 0));

  // 更新品种下拉框
  if (m_symbolComboBox->findText(data.symbol) == -1) {
    m_symbolComboBox->addItem(data.symbol);
  }
}

void QuickOperationPanel::updateAccountInfo(const MT5::AccountInfo &info) {
  m_currentAccountInfo = info;
}

void QuickOperationPanel::initUI() {
  // 设置面板样式
  setStyleSheet("QWidget { background-color: #ffffff; border: none; }");

  // 创建主布局
  m_mainLayout = new QVBoxLayout(this);
  m_mainLayout->setSpacing(15);
  m_mainLayout->setContentsMargins(10, 10, 10, 10);

  // 创建行情信息组
  m_marketInfoGroup = new QGroupBox("行情信息");
  m_marketInfoGroup->setStyleSheet(
      "QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; "
      "border-radius: 4px; padding: 10px; }");

  QGridLayout *marketInfoLayout = new QGridLayout(m_marketInfoGroup);
  marketInfoLayout->setSpacing(10);

  m_symbolLabel = new QLabel("品种：XAUUSD");
  m_bidLabel = new QLabel("买价：0.00");
  m_askLabel = new QLabel("卖价：0.00");
  m_spreadLabel = new QLabel("点差：0");

  marketInfoLayout->addWidget(m_symbolLabel, 0, 0);
  marketInfoLayout->addWidget(m_bidLabel, 0, 1);
  marketInfoLayout->addWidget(m_askLabel, 1, 0);
  marketInfoLayout->addWidget(m_spreadLabel, 1, 1);

  m_mainLayout->addWidget(m_marketInfoGroup);

  // 创建快捷操作组 - 合并开仓、平仓、挂单
  QGroupBox *quickOpsGroup = new QGroupBox("快捷操作");
  quickOpsGroup->setStyleSheet(
      "QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; "
      "border-radius: 4px; padding: 10px; }");

  QGridLayout *quickOpsLayout = new QGridLayout(quickOpsGroup);
  quickOpsLayout->setSpacing(10);

  // 品种选择
  QLabel *symbolLabel = new QLabel("品种：");
  m_symbolComboBox = new QComboBox();
  m_symbolComboBox->addItem("XAUUSD");
  m_symbolComboBox->addItem("XAGUSD");
  quickOpsLayout->addWidget(symbolLabel, 0, 0);
  quickOpsLayout->addWidget(m_symbolComboBox, 0, 1);

  // 手数选择
  QLabel *volumeLabel = new QLabel("手数：");
  m_volumeComboBox = new QComboBox();
  m_volumeComboBox->addItem("0.01");
  m_volumeComboBox->addItem("0.05");
  m_volumeComboBox->addItem("0.1");
  m_volumeComboBox->addItem("0.2");
  m_volumeComboBox->addItem("0.5");
  m_volumeComboBox->addItem("1.0");
  m_volumeComboBox->addItem("2.0");
  m_volumeComboBox->addItem("5.0");
  quickOpsLayout->addWidget(volumeLabel, 1, 0);
  quickOpsLayout->addWidget(m_volumeComboBox, 1, 1);

  // 止损设置
  QLabel *stopLossLabel = new QLabel("止损：");
  m_stopLossEdit = new QLineEdit("0");
  m_stopLossEdit->setValidator(new QDoubleValidator(0, 10000, 2, this));
  quickOpsLayout->addWidget(stopLossLabel, 2, 0);
  quickOpsLayout->addWidget(m_stopLossEdit, 2, 1);

  // 止盈设置
  QLabel *takeProfitLabel = new QLabel("止盈：");
  m_takeProfitEdit = new QLineEdit("0");
  m_takeProfitEdit->setValidator(new QDoubleValidator(0, 10000, 2, this));
  quickOpsLayout->addWidget(takeProfitLabel, 3, 0);
  quickOpsLayout->addWidget(m_takeProfitEdit, 3, 1);

  // 开仓按钮
  QHBoxLayout *openButtonLayout = new QHBoxLayout();
  m_buyButton = new QPushButton("买入");
  m_buyButton->setStyleSheet(
      "QPushButton { background-color: #4CAF50; color: white; font-size: 16px; "
      "font-weight: bold; padding: 15px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #45a049; }");
  m_buyButton->setMinimumHeight(50);

  m_sellButton = new QPushButton("卖出");
  m_sellButton->setStyleSheet(
      "QPushButton { background-color: #f44336; color: white; font-size: 16px; "
      "font-weight: bold; padding: 15px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #da190b; }");
  m_sellButton->setMinimumHeight(50);

  openButtonLayout->addWidget(m_buyButton);
  openButtonLayout->addWidget(m_sellButton);
  quickOpsLayout->addLayout(openButtonLayout, 4, 0, 1, 2);

  // 一键平仓按钮（最大）
  m_closeAllButton = new QPushButton("一键平仓");
  m_closeAllButton->setStyleSheet(
      "QPushButton { background-color: #9C27B0; color: white; font-size: 18px; "
      "font-weight: bold; padding: 15px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #7B1FA2; }");
  m_closeAllButton->setMinimumHeight(60);
  quickOpsLayout->addWidget(m_closeAllButton, 5, 0, 1, 2);

  // 平多单和平空单按钮（与挂单按钮同尺寸，水平布局）
  QHBoxLayout *closeButtonsLayout = new QHBoxLayout();
  m_closeBuyButton = new QPushButton("平多单");
  m_closeBuyButton->setStyleSheet(
      "QPushButton { background-color: #4CAF50; color: white; font-size: 14px; "
      "padding: 8px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #45a049; }");
  m_closeBuyButton->setMinimumHeight(35);

  m_closeSellButton = new QPushButton("平空单");
  m_closeSellButton->setStyleSheet(
      "QPushButton { background-color: #f44336; color: white; font-size: 14px; "
      "padding: 8px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #da190b; }");
  m_closeSellButton->setMinimumHeight(35);

  closeButtonsLayout->addWidget(m_closeBuyButton);
  closeButtonsLayout->addWidget(m_closeSellButton);
  quickOpsLayout->addLayout(closeButtonsLayout, 6, 0, 1, 2);

  // 挂单按钮（与平多单/平空单按钮同尺寸）
  m_pendingOrderButton = new QPushButton("挂单");
  m_pendingOrderButton->setStyleSheet(
      "QPushButton { background-color: #00BCD4; color: white; font-size: 14px; "
      "padding: 8px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #0097A7; }");
  m_pendingOrderButton->setMinimumHeight(35);
  quickOpsLayout->addWidget(m_pendingOrderButton, 7, 0, 1, 2);

  m_mainLayout->addWidget(quickOpsGroup);

  // 设置伸缩
  m_mainLayout->addStretch();
}

void QuickOperationPanel::initConnections() {
  // 连接按钮信号
  connect(m_buyButton, &QPushButton::clicked, this,
          &QuickOperationPanel::onBuyButtonClicked);
  connect(m_sellButton, &QPushButton::clicked, this,
          &QuickOperationPanel::onSellButtonClicked);
  connect(m_closeAllButton, &QPushButton::clicked, this,
          &QuickOperationPanel::onCloseAllButtonClicked);
  connect(m_closeBuyButton, &QPushButton::clicked, this,
          &QuickOperationPanel::onCloseBuyButtonClicked);
  connect(m_closeSellButton, &QPushButton::clicked, this,
          &QuickOperationPanel::onCloseSellButtonClicked);
  connect(m_pendingOrderButton, &QPushButton::clicked, this,
          &QuickOperationPanel::onPendingOrderButtonClicked);
}

void QuickOperationPanel::onBuyButtonClicked() {
  executeTrade(m_symbolComboBox->currentText(), MT5::Direction::Buy,
               m_volumeComboBox->currentText().toDouble(),
               m_stopLossEdit->text().toDouble(),
               m_takeProfitEdit->text().toDouble());
}

void QuickOperationPanel::onSellButtonClicked() {
  executeTrade(m_symbolComboBox->currentText(), MT5::Direction::Sell,
               m_volumeComboBox->currentText().toDouble(),
               m_stopLossEdit->text().toDouble(),
               m_takeProfitEdit->text().toDouble());
}

void QuickOperationPanel::onCloseAllButtonClicked() { executeCloseAll(); }

void QuickOperationPanel::onCloseBuyButtonClicked() {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    emit orderExecuted(false, "MT5连接未建立");
    QMessageBox::warning(this, "交易失败", "MT5连接未建立，请先登录");
    return;
  }

  // 执行异步平多单操作
  m_mt5Connector->closeBuyOrdersAsync(
      m_symbolComboBox->currentText(), [this](const MT5::TradeResult &result) {
        if (result.success) {
          emit orderExecuted(
              true, QString("平多单成功，订单号：%1").arg(result.ticket));
          QMessageBox::information(
              this, "交易成功",
              QString("平多单成功，订单号：%1").arg(result.ticket));
        } else {
          emit orderExecuted(false, result.errorMessage);
          QMessageBox::warning(this, "交易失败", result.errorMessage);
        }
      });
}

void QuickOperationPanel::onCloseSellButtonClicked() {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    emit orderExecuted(false, "MT5连接未建立");
    QMessageBox::warning(this, "交易失败", "MT5连接未建立，请先登录");
    return;
  }

  // 执行异步平空单操作
  m_mt5Connector->closeSellOrdersAsync(
      m_symbolComboBox->currentText(), [this](const MT5::TradeResult &result) {
        if (result.success) {
          emit orderExecuted(
              true, QString("平空单成功，订单号：%1").arg(result.ticket));
          QMessageBox::information(
              this, "交易成功",
              QString("平空单成功，订单号：%1").arg(result.ticket));
        } else {
          emit orderExecuted(false, result.errorMessage);
          QMessageBox::warning(this, "交易失败", result.errorMessage);
        }
      });
}

void QuickOperationPanel::onPendingOrderButtonClicked() {
  emit pendingOrderRequested();
}

void QuickOperationPanel::executeTrade(const QString &symbol,
                                       MT5::Direction direction, double volume,
                                       double stopLoss, double takeProfit) {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    emit orderExecuted(false, "MT5连接未建立");
    QMessageBox::warning(this, "交易失败", "MT5连接未建立，请先登录");
    return;
  }

  // 执行异步开仓操作
  m_mt5Connector->openMarketOrderAsync(
      symbol, direction, volume, stopLoss, takeProfit,
      [this](const MT5::TradeResult &result) {
        if (result.success) {
          emit orderExecuted(
              true, QString("开仓成功，订单号：%1").arg(result.ticket));
          QMessageBox::information(
              this, "交易成功",
              QString("开仓成功，订单号：%1").arg(result.ticket));
        } else {
          emit orderExecuted(false, result.errorMessage);
          QMessageBox::warning(this, "交易失败", result.errorMessage);
        }
      });
}

void QuickOperationPanel::executeClose(const QString &ticket, double volume) {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    emit orderExecuted(false, "MT5连接未建立");
    QMessageBox::warning(this, "交易失败", "MT5连接未建立，请先登录");
    return;
  }

  // 执行异步平仓操作
  m_mt5Connector->closeOrderAsync(
      ticket, volume, [this](const MT5::TradeResult &result) {
        if (result.success) {
          emit orderExecuted(
              true, QString("平仓成功，订单号：%1").arg(result.ticket));
          QMessageBox::information(
              this, "交易成功",
              QString("平仓成功，订单号：%1").arg(result.ticket));
        } else {
          emit orderExecuted(false, result.errorMessage);
          QMessageBox::warning(this, "交易失败", result.errorMessage);
        }
      });
}

void QuickOperationPanel::executeCloseAll() {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    emit orderExecuted(false, "MT5连接未建立");
    QMessageBox::warning(this, "交易失败", "MT5连接未建立，请先登录");
    return;
  }

  // 执行异步平仓所有操作
  m_mt5Connector->closeAllOrdersAsync([this](const MT5::TradeResult &result) {
    if (result.success) {
      emit orderExecuted(true,
                         QString("平仓成功，订单号：%1").arg(result.ticket));
      QMessageBox::information(
          this, "交易成功", QString("平仓成功，订单号：%1").arg(result.ticket));
    } else {
      emit orderExecuted(false, result.errorMessage);
      QMessageBox::warning(this, "交易失败", result.errorMessage);
    }
  });
}
