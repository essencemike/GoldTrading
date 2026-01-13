#include "positionpanel.h"
#include <QDateTime>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>

PositionPanel::PositionPanel(QWidget *parent)
    : QWidget(parent), m_mt5Connector(nullptr), m_positionsModel(nullptr) {
  initUI();
  initConnections();
}

PositionPanel::~PositionPanel() {
  if (m_positionsModel)
    delete m_positionsModel;
}

void PositionPanel::initialize() {
  // 初始化持仓信息
  loadPositions();

  // 如果有MT5连接，更新持仓信息
  if (m_mt5Connector) {
    updatePositions(m_mt5Connector->getPositions());
  }
}

void PositionPanel::setMT5Connector(MT5Connector *connector) {
  m_mt5Connector = connector;
}

void PositionPanel::updatePositions(const QList<MT5::PositionInfo> &positions) {
  m_currentPositions = positions;

  // 更新持仓信息表格
  m_positionsModel->clear();

  // 设置表格列名
  QStringList headers = {"订单号", "品种", "方向",     "手数",     "开仓价格",
                         "止损",   "止盈", "当前价格", "浮动盈亏", "开仓时间"};
  m_positionsModel->setHorizontalHeaderLabels(headers);

  // 添加数据行
  for (const auto &position : positions) {
    QList<QStandardItem *> row;

    // 订单号
    row.append(new QStandardItem(position.ticket));

    // 品种
    row.append(new QStandardItem(position.symbol));

    // 方向
    row.append(new QStandardItem(
        position.direction == MT5::Direction::Buy ? "买入" : "卖出"));

    // 手数
    row.append(new QStandardItem(QString::number(position.volume, 'f', 2)));

    // 开仓价格
    row.append(new QStandardItem(QString::number(position.openPrice, 'f', 5)));

    // 止损
    row.append(new QStandardItem(QString::number(position.stopLoss, 'f', 5)));

    // 止盈
    row.append(new QStandardItem(QString::number(position.takeProfit, 'f', 5)));

    // 当前价格
    row.append(
        new QStandardItem(QString::number(position.currentPrice, 'f', 5)));

    // 浮动盈亏
    QStandardItem *profitItem =
        new QStandardItem(QString::number(position.profit, 'f', 2));
    if (position.profit > 0)
      profitItem->setForeground(QBrush(Qt::green));
    else if (position.profit < 0)
      profitItem->setForeground(QBrush(Qt::red));
    row.append(profitItem);

    // 开仓时间
    QDateTime dateTime = position.openTime;
    row.append(new QStandardItem(dateTime.toString("yyyy-MM-dd HH:mm:ss")));

    m_positionsModel->appendRow(row);
  }

  // 调整表格列宽
  for (int i = 0; i < m_positionsModel->columnCount(); i++) {
    m_positionsTable->horizontalHeader()->setSectionResizeMode(
        i, QHeaderView::ResizeToContents);
  }

  // 调整最后一列以填充剩余空间
  m_positionsTable->horizontalHeader()->setSectionResizeMode(
      m_positionsModel->columnCount() - 1, QHeaderView::Stretch);
}

void PositionPanel::onPositionTableDoubleClicked(const QModelIndex &index) {
  // 获取选中的持仓
  int row = index.row();
  if (row >= m_currentPositions.size())
    return;

  const MT5::PositionInfo &position = m_currentPositions[row];

  // 确认平仓操作
  QMessageBox::StandardButton reply;
  reply = QMessageBox::question(
      this, "平仓确认", 
      QString("确定要平仓 %1 %2 %3 手吗？")
          .arg(position.symbol)
          .arg(position.direction == MT5::Direction::Buy ? "买入" : "卖出")
          .arg(position.volume),
      QMessageBox::Yes | QMessageBox::No);

  if (reply == QMessageBox::Yes) {
    executeClose(position.ticket, position.volume);
  }
}

void PositionPanel::initUI() {
  // 设置面板样式
  setStyleSheet("QWidget { background-color: #ffffff; border: none; }");

  // 创建主布局
  m_mainLayout = new QVBoxLayout(this);
  m_mainLayout->setSpacing(10);
  m_mainLayout->setContentsMargins(10, 10, 10, 10);

  // 创建持仓信息组
  m_positionsGroup = new QGroupBox("当前持仓");
  m_positionsGroup->setStyleSheet(
      "QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; "
      "border-radius: 4px; padding: 10px; }");

  QVBoxLayout *positionsLayout = new QVBoxLayout(m_positionsGroup);

  // 创建持仓信息表格
  m_positionsTable = new QTableView(this);
  m_positionsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
  m_positionsTable->setSelectionMode(QAbstractItemView::SingleSelection);
  m_positionsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
  m_positionsTable->horizontalHeader()->setStretchLastSection(true);
  m_positionsTable->verticalHeader()->setVisible(false);

  // 创建表格模型
  m_positionsModel = new QStandardItemModel(this);
  QStringList headers = {"订单号", "品种", "方向",     "手数",     "开仓价格",
                         "止损",   "止盈", "当前价格", "浮动盈亏", "开仓时间"};
  m_positionsModel->setHorizontalHeaderLabels(headers);
  m_positionsTable->setModel(m_positionsModel);

  positionsLayout->addWidget(m_positionsTable);

  m_mainLayout->addWidget(m_positionsGroup);
}

void PositionPanel::initConnections() {
  // 连接表格双击信号
  connect(m_positionsTable, &QTableView::doubleClicked, this,
          &PositionPanel::onPositionTableDoubleClicked);
}

void PositionPanel::loadPositions() {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    // 如果没有MT5连接，使用模拟数据
    QList<MT5::PositionInfo> mockPositions;

    // 创建模拟持仓信息
    MT5::PositionInfo position1;
    position1.ticket = "123458";
    position1.symbol = "XAUUSD";
    position1.direction = MT5::Direction::Buy;
    position1.volume = 0.1;
    position1.openPrice = 1925.00;
    position1.stopLoss = 1920.00;
    position1.takeProfit = 1935.00;
    position1.openTime = QDateTime::currentDateTime().addSecs(-600);
    position1.currentPrice = 1928.50;
    position1.profit = 35.00;
    mockPositions.append(position1);

    MT5::PositionInfo position2;
    position2.ticket = "123459";
    position2.symbol = "XAUUSD";
    position2.direction = MT5::Direction::Sell;
    position2.volume = 0.05;
    position2.openPrice = 1930.00;
    position2.stopLoss = 1935.00;
    position2.takeProfit = 1920.00;
    position2.openTime = QDateTime::currentDateTime().addSecs(-300);
    position2.currentPrice = 1928.50;
    position2.profit = 7.50;
    mockPositions.append(position2);

    updatePositions(mockPositions);
    return;
  }

  // 从MT5加载持仓信息
  QList<MT5::PositionInfo> positions = m_mt5Connector->getPositions();
  updatePositions(positions);
}

void PositionPanel::executeClose(const QString &ticket, double volume) {
  if (!m_mt5Connector || !m_mt5Connector->isConnected()) {
    // 模拟平仓操作
    emit orderExecuted(true, QString("模拟平仓成功，订单号：%1").arg(ticket));
    QMessageBox::information(this, "交易成功",
                             QString("模拟平仓成功，订单号：%1").arg(ticket));

    // 移除模拟持仓
    for (int i = 0; i < m_currentPositions.size(); i++) {
      if (m_currentPositions[i].ticket == ticket) {
        m_currentPositions.removeAt(i);
        break;
      }
    }

    updatePositions(m_currentPositions);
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

          // 刷新持仓信息
          loadPositions();
        } else {
          emit orderExecuted(false, result.errorMessage);
          QMessageBox::warning(this, "交易失败", result.errorMessage);
        }
      });
}
