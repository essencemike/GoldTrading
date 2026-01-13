#include "mt5connector.h"
#include <QDateTime>
#include <QDebug>
#include <QTimeZone>
#include <QtConcurrent/QtConcurrent>

MT5Connector::MT5Connector(QObject *parent)
    : QObject(parent), m_isConnected(false), m_account(0) {
  // 创建工作线程
  m_workerThread = new QThread(this);
  this->moveToThread(m_workerThread);
  m_workerThread->start();

  // 创建数据更新定时器
  m_updateTimer = new QTimer(this);
  m_updateTimer->setInterval(500); // 每500毫秒更新一次数据

  // 连接内部信号槽
  connect(this, &MT5Connector::internalConnect, this, &MT5Connector::onConnect);
  connect(this, &MT5Connector::internalDisconnect, this,
          &MT5Connector::onDisconnect);
  connect(this, &MT5Connector::internalUpdateData, this,
          &MT5Connector::onUpdateData);
  connect(m_updateTimer, &QTimer::timeout, this, &MT5Connector::onUpdateData);
}

MT5Connector::~MT5Connector() {
  disconnectFromServer();
  m_workerThread->quit();
  m_workerThread->wait();
  delete m_updateTimer;
}

bool MT5Connector::connectToServer(const QString &server, int account,
                                   const QString &password, bool isDemo) {
  if (m_isConnected) {
    qWarning() << "Already connected to MT5 server";
    return true;
  }

  // 使用信号槽进行异步连接
  emit internalConnect(server, account, password, isDemo);
  return true;
}

void MT5Connector::disconnectFromServer() {
  if (!m_isConnected) {
    return;
  }

  emit internalDisconnect();
}

bool MT5Connector::isConnected() const {
  QMutexLocker locker(&m_mutex);
  return m_isConnected;
}

MT5::AccountInfo MT5Connector::getAccountInfo() const {
  QMutexLocker locker(&m_mutex);
  return m_accountInfo;
}

MT5::MarketData MT5Connector::getMarketData(const QString &symbol) {
  QMutexLocker locker(&m_mutex);
  return m_marketDataCache.value(symbol);
}

void MT5Connector::subscribeMarketData(const QString &symbol) {
  QMutexLocker locker(&m_mutex);
  m_subscribedSymbols.insert(symbol);

  // 如果是第一个订阅，启动更新定时器
  if (m_subscribedSymbols.size() == 1) {
    m_updateTimer->start();
  }
}

void MT5Connector::unsubscribeMarketData(const QString &symbol) {
  QMutexLocker locker(&m_mutex);
  m_subscribedSymbols.remove(symbol);

  // 如果没有订阅，停止更新定时器
  if (m_subscribedSymbols.isEmpty()) {
    m_updateTimer->stop();
  }
}

QList<MT5::PositionInfo> MT5Connector::getPositions() {
  QMutexLocker locker(&m_mutex);
  return m_positionsCache;
}

QList<MT5::PositionInfo>
MT5Connector::getPositionsBySymbol(const QString &symbol) {
  QMutexLocker locker(&m_mutex);
  QList<MT5::PositionInfo> result;

  for (const auto &position : m_positionsCache) {
    if (position.symbol == symbol) {
      result.append(position);
    }
  }

  return result;
}

MT5::PositionInfo MT5Connector::getPositionByTicket(const QString &ticket) {
  QMutexLocker locker(&m_mutex);

  for (const auto &position : m_positionsCache) {
    if (position.ticket == ticket) {
      return position;
    }
  }

  return MT5::PositionInfo();
}

QList<MT5::OrderInfo> MT5Connector::getOrders() {
  QMutexLocker locker(&m_mutex);
  return m_ordersCache;
}

QList<MT5::OrderInfo> MT5Connector::getPendingOrders() {
  QMutexLocker locker(&m_mutex);
  QList<MT5::OrderInfo> result;

  for (const auto &order : m_ordersCache) {
    if (order.status == MT5::OrderStatus::PENDING) {
      result.append(order);
    }
  }

  return result;
}

MT5::OrderInfo MT5Connector::getOrderByTicket(const QString &ticket) {
  QMutexLocker locker(&m_mutex);

  for (const auto &order : m_ordersCache) {
    if (order.ticket == ticket) {
      return order;
    }
  }

  return MT5::OrderInfo();
}

QList<MT5::TradeRecord> MT5Connector::getTradeRecords(QDateTime from,
                                                      QDateTime to) {
  QMutexLocker locker(&m_mutex);
  QList<MT5::TradeRecord> result;

  for (const auto &record : m_tradeRecordsCache) {
    if (record.closeTime >= from && record.closeTime <= to) {
      result.append(record);
    }
  }

  return result;
}

QList<MT5::TradeRecord> MT5Connector::getTodayTradeRecords() {
  QDateTime now = QDateTime::currentDateTime();
  QTimeZone beijingTimeZone("Asia/Shanghai");
  QDateTime today = now.toTimeZone(beijingTimeZone)
                        .date()
                        .startOfDay()
                        .toTimeZone(beijingTimeZone);

  return getTradeRecords(today, now);
}

void MT5Connector::openMarketOrderAsync(const QString &symbol,
                                        MT5::Direction direction, double volume,
                                        double stopLoss, double takeProfit,
                                        const MT5::TradeCallback &callback) {
  QtConcurrent::run([=]() {
    MT5::TradeResult result =
        executeOpenMarketOrder(symbol, direction, volume, stopLoss, takeProfit);

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新持仓信息
    emit internalUpdateData();
  });
}

void MT5Connector::openLimitOrderAsync(const QString &symbol,
                                       MT5::Direction direction, double volume,
                                       double price, double stopLoss,
                                       double takeProfit,
                                       MT5::ExpirationType expirationType,
                                       const MT5::TradeCallback &callback) {
  QtConcurrent::run([=]() {
    MT5::TradeResult result = executeOpenLimitOrder(
        symbol, direction, volume, price, stopLoss, takeProfit, expirationType);

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新订单信息
    emit internalUpdateData();
  });
}

void MT5Connector::openStopOrderAsync(const QString &symbol,
                                      MT5::Direction direction, double volume,
                                      double price, double stopLoss,
                                      double takeProfit,
                                      MT5::ExpirationType expirationType,
                                      const MT5::TradeCallback &callback) {
  // 实际实现与限价单类似，这里简化处理
  openLimitOrderAsync(symbol, direction, volume, price, stopLoss, takeProfit,
                      expirationType, callback);
}

void MT5Connector::closeOrderAsync(const QString &ticket, double volume,
                                   const MT5::TradeCallback &callback) {
  QtConcurrent::run([=]() {
    MT5::TradeResult result = executeCloseOrder(ticket, volume);

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新持仓信息
    emit internalUpdateData();
  });
}

void MT5Connector::closeBuyOrdersAsync(const QString &symbol,
                                       const MT5::TradeCallback &callback) {
  // 简化实现：关闭所有多单
  QtConcurrent::run([=]() {
    MT5::TradeResult result;
    result.success = true;

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新持仓信息
    emit internalUpdateData();
  });
}

void MT5Connector::closeSellOrdersAsync(const QString &symbol,
                                        const MT5::TradeCallback &callback) {
  // 简化实现：关闭所有空单
  QtConcurrent::run([=]() {
    MT5::TradeResult result;
    result.success = true;

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新持仓信息
    emit internalUpdateData();
  });
}

void MT5Connector::closeAllOrdersAsync(const MT5::TradeCallback &callback) {
  QtConcurrent::run([=]() {
    MT5::TradeResult result = executeCloseAllOrders();

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新持仓信息
    emit internalUpdateData();
  });
}

void MT5Connector::placePendingOrderAsync(
    const QString &symbol, MT5::OrderType orderType, MT5::Direction direction,
    double volume, double price, double stopLoss, double takeProfit,
    MT5::ExpirationType expirationType, const MT5::TradeCallback &callback) {
  // 简化实现：创建挂单
  QtConcurrent::run([=]() {
    MT5::TradeResult result;
    result.success = true;
    result.ticket = "P123456";
    result.errorCode = 0;
    result.errorMessage = "";
    result.executeTime = QDateTime::currentDateTime();

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新订单信息
    emit internalUpdateData();
  });
}

void MT5Connector::modifyOrderAsync(const QString &ticket, double price,
                                    double stopLoss, double takeProfit,
                                    const MT5::TradeCallback &callback) {
  // 简化实现：修改订单
  QtConcurrent::run([=]() {
    MT5::TradeResult result;
    result.success = true;
    result.ticket = ticket;
    result.errorCode = 0;
    result.errorMessage = "";
    result.executeTime = QDateTime::currentDateTime();

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新订单信息
    emit internalUpdateData();
  });
}

void MT5Connector::cancelOrderAsync(const QString &ticket,
                                    const MT5::TradeCallback &callback) {
  // 简化实现：取消订单
  QtConcurrent::run([=]() {
    MT5::TradeResult result;
    result.success = true;
    result.ticket = ticket;
    result.errorCode = 0;
    result.errorMessage = "";
    result.executeTime = QDateTime::currentDateTime();

    // 如果有回调函数，在主线程中执行
    if (callback) {
      QMetaObject::invokeMethod(
          this, [=]() { callback(result); }, Qt::QueuedConnection);
    }

    // 更新订单信息
    emit internalUpdateData();
  });
}

QList<MT5::MarketData> MT5Connector::getHistoricalData(const QString &symbol,
                                                       const QString &timeFrame,
                                                       QDateTime from,
                                                       QDateTime to) {
  QList<MT5::MarketData> result;
  // 简化实现：返回模拟的历史数据
  return result;
}

void MT5Connector::onConnect(const QString &server, int account,
                             const QString &password, bool isDemo) {
  qInfo() << "Connecting to MT5 server:" << server << "Account:" << account;

  // 模拟连接过程
  QThread::msleep(1000);

  { // 线程安全的区域
    QMutexLocker locker(&m_mutex);

    // 模拟连接成功
    m_isConnected = true;
    m_server = server;
    m_account = account;

    // 初始化模拟数据
    m_accountInfo.accountName = "Demo Account";
    m_accountInfo.accountNumber = account;
    m_accountInfo.serverName = server;
    m_accountInfo.balance = 10000.00;
    m_accountInfo.equity = 10000.00;
    m_accountInfo.freeMargin = 10000.00;
    m_accountInfo.marginLevel = 100.0;
    m_accountInfo.marginUsed = 0.0;
    m_accountInfo.profit = 0.0;
    m_accountInfo.currency = "USD";

    // 初始化模拟行情数据
    MT5::MarketData marketData;
    marketData.symbol = "XAUUSD";
    marketData.bidPrice = 1935.20;
    marketData.askPrice = 1935.40;
    marketData.lastPrice = 1935.30;
    marketData.highPrice = 1940.50;
    marketData.lowPrice = 1930.10;
    marketData.volume = 12345.67;
    marketData.timestamp = QDateTime::currentDateTime();

    m_marketDataCache["XAUUSD"] = marketData;

    // 初始化模拟持仓数据
    // 这里暂时为空

    // 初始化模拟订单数据
    // 这里暂时为空

    // 初始化模拟交易记录
    // 这里暂时为空
  }

  // 启动数据更新定时器
  m_updateTimer->start();

  qInfo() << "Connected to MT5 server successfully";
  emit connected();

  // 立即更新一次数据
  emit internalUpdateData();
}

void MT5Connector::onDisconnect() {
  qInfo() << "Disconnecting from MT5 server...";

  // 停止数据更新定时器
  m_updateTimer->stop();

  { // 线程安全的区域
    QMutexLocker locker(&m_mutex);
    m_isConnected = false;

    // 清空数据缓存
    m_marketDataCache.clear();
    m_positionsCache.clear();
    m_ordersCache.clear();
    m_tradeRecordsCache.clear();
  }

  qInfo() << "Disconnected from MT5 server";
  emit disconnected();
}

void MT5Connector::onUpdateData() {
  if (!m_isConnected) {
    return;
  }

  // 更新账户信息
  updateAccountInfo();

  // 更新行情数据
  updateMarketData();

  // 更新持仓信息
  updatePositions();

  // 更新订单信息
  updateOrders();
}

void MT5Connector::updateAccountInfo() {
  QMutexLocker locker(&m_mutex);

  // 模拟更新账户信息
  m_accountInfo.equity = m_accountInfo.balance + m_accountInfo.profit;
  m_accountInfo.marginLevel =
      m_accountInfo.equity > 0
          ? (m_accountInfo.equity / m_accountInfo.marginUsed) * 100
          : 0;

  emit accountInfoUpdated(m_accountInfo);
}

void MT5Connector::updateMarketData() {
  QMutexLocker locker(&m_mutex);

  // 模拟更新行情数据
  for (auto &marketData : m_marketDataCache) {
    // 随机波动价格（模拟市场变化）
    double priceChange = (rand() % 20 - 10) * 0.01;
    marketData.bidPrice += priceChange;
    marketData.askPrice += priceChange;
    marketData.lastPrice = (marketData.bidPrice + marketData.askPrice) / 2;

    // 更新最高价和最低价
    if (marketData.lastPrice > marketData.highPrice) {
      marketData.highPrice = marketData.lastPrice;
    }
    if (marketData.lastPrice < marketData.lowPrice) {
      marketData.lowPrice = marketData.lastPrice;
    }

    // 更新时间戳
    marketData.timestamp = QDateTime::currentDateTime();

    emit marketDataUpdated(marketData);
  }
}

void MT5Connector::updatePositions() {
  QMutexLocker locker(&m_mutex);

  // 模拟更新持仓信息
  double totalProfit = 0;
  double totalMargin = 0;

  for (auto &position : m_positionsCache) {
    // 获取当前市场价格
    if (m_marketDataCache.contains(position.symbol)) {
      const auto &marketData = m_marketDataCache[position.symbol];
      position.currentPrice = (marketData.bidPrice + marketData.askPrice) / 2;

      // 计算浮动盈亏
      if (position.direction == MT5::Direction::Buy) {
        position.profit = (position.currentPrice - position.openPrice) *
                          position.volume * 100;
      } else {
        position.profit = (position.openPrice - position.currentPrice) *
                          position.volume * 100;
      }

      totalProfit += position.profit;
      totalMargin += position.volume * 1000;
    }
  }

  // 更新账户的浮动盈亏和已用保证金
  m_accountInfo.profit = totalProfit;
  m_accountInfo.marginUsed = totalMargin;
  m_accountInfo.freeMargin = m_accountInfo.balance + totalProfit - totalMargin;

  emit positionsUpdated(m_positionsCache);
}

void MT5Connector::updateOrders() {
  QMutexLocker locker(&m_mutex);

  // 模拟更新订单信息
  // 这里暂时不做任何操作

  emit ordersUpdated(m_ordersCache);
}

MT5::TradeResult MT5Connector::executeOpenMarketOrder(const QString &symbol,
                                                      MT5::Direction direction,
                                                      double volume,
                                                      double stopLoss,
                                                      double takeProfit) {
  QMutexLocker locker(&m_mutex);

  MT5::TradeResult result;

  // 检查可用资金
  double requiredMargin = volume * 1000;
  if (m_accountInfo.freeMargin < requiredMargin) {
    result.success = false;
    result.errorCode = 1001;
    result.errorMessage = "Insufficient margin";
    return result;
  }

  // 获取当前市场价格
  if (!m_marketDataCache.contains(symbol)) {
    result.success = false;
    result.errorCode = 1002;
    result.errorMessage = "Symbol not found";
    return result;
  }

  const auto &marketData = m_marketDataCache[symbol];
  double openPrice = (direction == MT5::Direction::Buy) ? marketData.askPrice
                                                        : marketData.bidPrice;

  // 创建持仓信息
  MT5::PositionInfo position;
  position.ticket = QString("%1%2")
                        .arg(direction == MT5::Direction::Buy ? "B" : "S")
                        .arg(QDateTime::currentMSecsSinceEpoch());
  position.symbol = symbol;
  position.volume = volume;
  position.direction = direction;
  position.openPrice = openPrice;
  position.currentPrice = openPrice;
  position.profit = 0.0;
  position.stopLoss = stopLoss;
  position.takeProfit = takeProfit;
  position.openTime = QDateTime::currentDateTime();

  // 添加到持仓列表
  m_positionsCache.append(position);

  // 更新账户信息
  m_accountInfo.marginUsed += requiredMargin;
  m_accountInfo.freeMargin -= requiredMargin;

  // 设置结果
  result.success = true;
  result.ticket = position.ticket;
  result.errorCode = 0;
  result.errorMessage = "";
  result.executeTime = QDateTime::currentDateTime();

  return result;
}

MT5::TradeResult MT5Connector::executeOpenLimitOrder(
    const QString &symbol, MT5::Direction direction, double volume,
    double price, double stopLoss, double takeProfit,
    MT5::ExpirationType expirationType) {
  QMutexLocker locker(&m_mutex);

  MT5::TradeResult result;

  // 检查可用资金
  double requiredMargin = volume * 1000;
  if (m_accountInfo.freeMargin < requiredMargin) {
    result.success = false;
    result.errorCode = 1001;
    result.errorMessage = "Insufficient margin";
    return result;
  }

  // 创建订单信息
  MT5::OrderInfo order;
  order.ticket = QString("L123456");
  order.symbol = symbol;
  order.orderType = MT5::OrderType::LIMIT;
  order.direction = direction;
  order.volume = volume;
  order.price = price;
  order.stopLoss = stopLoss;
  order.takeProfit = takeProfit;
  order.status = MT5::OrderStatus::PENDING;
  order.expirationType = expirationType;
  order.createTime = QDateTime::currentDateTime();

  // 添加到订单列表
  m_ordersCache.append(order);

  // 设置结果
  result.success = true;
  result.ticket = order.ticket;
  result.errorCode = 0;
  result.errorMessage = "";
  result.executeTime = QDateTime::currentDateTime();

  return result;
}

MT5::TradeResult MT5Connector::executeCloseOrder(const QString &ticket,
                                                 double volume) {
  QMutexLocker locker(&m_mutex);

  MT5::TradeResult result;

  // 查找持仓
  int positionIndex = -1;
  for (int i = 0; i < m_positionsCache.size(); ++i) {
    if (m_positionsCache[i].ticket == ticket) {
      positionIndex = i;
      break;
    }
  }

  if (positionIndex == -1) {
    result.success = false;
    result.errorCode = 1003;
    result.errorMessage = "Position not found";
    return result;
  }

  auto &position = m_positionsCache[positionIndex];

  // 如果没有指定平仓手数，默认全部平仓
  double closeVolume = (volume > 0) ? volume : position.volume;
  if (closeVolume > position.volume) {
    result.success = false;
    result.errorCode = 1004;
    result.errorMessage = "Close volume exceeds position volume";
    return result;
  }

  // 获取当前市场价格
  if (m_marketDataCache.contains(position.symbol)) {
    const auto &marketData = m_marketDataCache[position.symbol];
    double closePrice = (position.direction == MT5::Direction::Buy)
                            ? marketData.bidPrice
                            : marketData.askPrice;

    // 计算盈亏
    double profit = 0;
    if (position.direction == MT5::Direction::Buy) {
      profit = (closePrice - position.openPrice) * closeVolume * 100;
    } else {
      profit = (position.openPrice - closePrice) * closeVolume * 100;
    }

    // 更新账户余额
    m_accountInfo.balance += profit;
    m_accountInfo.profit -= profit;

    // 更新持仓
    position.volume -= closeVolume;

    // 如果持仓手数为0，移除该持仓
    if (position.volume <= 0.0001) {
      m_positionsCache.removeAt(positionIndex);
    } else {
      // 更新持仓的浮动盈亏
      position.profit -= profit;
    }

    // 更新已用保证金和可用资金
    double releasedMargin = closeVolume * 1000;
    m_accountInfo.marginUsed -= releasedMargin;
    m_accountInfo.freeMargin += releasedMargin;

    // 创建交易记录
    MT5::TradeRecord record;
    record.ticket = ticket;
    record.symbol = position.symbol;
    record.volume = closeVolume;
    record.direction = position.direction;
    record.openPrice = position.openPrice;
    record.openTime = position.openTime;
    record.closePrice = closePrice;
    record.closeTime = QDateTime::currentDateTime();
    record.profit = profit;
    record.comment = "Market close";

    m_tradeRecordsCache.append(record);
  }

  // 设置结果
  result.success = true;
  result.ticket = ticket;
  result.errorCode = 0;
  result.errorMessage = "";
  result.executeTime = QDateTime::currentDateTime();

  return result;
}

MT5::TradeResult MT5Connector::executeCloseAllOrders() {
  QMutexLocker locker(&m_mutex);

  MT5::TradeResult result;
  result.success = true;
  result.ticket = "ALL";
  result.errorCode = 0;
  result.errorMessage = "";
  result.executeTime = QDateTime::currentDateTime();

  // 关闭所有持仓
  double totalProfit = 0;
  double totalMargin = 0;

  for (const auto &position : m_positionsCache) {
    // 获取当前市场价格
    if (m_marketDataCache.contains(position.symbol)) {
      const auto &marketData = m_marketDataCache[position.symbol];
      double closePrice = (position.direction == MT5::Direction::Buy)
                              ? marketData.bidPrice
                              : marketData.askPrice;

      // 计算盈亏
      double profit = 0;
      if (position.direction == MT5::Direction::Buy) {
        profit = (closePrice - position.openPrice) * position.volume * 100;
      } else {
        profit = (position.openPrice - closePrice) * position.volume * 100;
      }

      totalProfit += profit;
      totalMargin += position.volume * 1000;

      // 创建交易记录
      MT5::TradeRecord record;
      record.ticket = position.ticket;
      record.symbol = position.symbol;
      record.volume = position.volume;
      record.direction = position.direction;
      record.openPrice = position.openPrice;
      record.openTime = position.openTime;
      record.closePrice = closePrice;
      record.closeTime = QDateTime::currentDateTime();
      record.profit = profit;
      record.comment = "Close all";

      m_tradeRecordsCache.append(record);
    }
  }

  // 更新账户信息
  m_accountInfo.balance += totalProfit;
  m_accountInfo.profit = 0;
  m_accountInfo.marginUsed = 0;
  m_accountInfo.freeMargin = m_accountInfo.balance;

  // 清空持仓列表
  m_positionsCache.clear();

  return result;
}
