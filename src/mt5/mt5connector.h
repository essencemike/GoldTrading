#ifndef MT5CONNECTOR_H
#define MT5CONNECTOR_H

#include <QObject>
#include <QThread>
#include <QTimer>
#include <QMutex>
#include "types.h"

class MT5Connector : public QObject
{
    Q_OBJECT

public:
    explicit MT5Connector(QObject *parent = nullptr);
    ~MT5Connector() override;
    
    // 连接相关功能
    bool connectToServer(const QString& server, int account, const QString& password, bool isDemo = false);
    void disconnectFromServer();
    bool isConnected() const;
    
    // 账户信息功能
    MT5::AccountInfo getAccountInfo() const;
    
    // 行情数据功能
    MT5::MarketData getMarketData(const QString& symbol);
    void subscribeMarketData(const QString& symbol);
    void unsubscribeMarketData(const QString& symbol);
    
    // 持仓信息功能
    QList<MT5::PositionInfo> getPositions();
    QList<MT5::PositionInfo> getPositionsBySymbol(const QString& symbol);
    MT5::PositionInfo getPositionByTicket(const QString& ticket);
    
    // 订单信息功能
    QList<MT5::OrderInfo> getOrders();
    QList<MT5::OrderInfo> getPendingOrders();
    MT5::OrderInfo getOrderByTicket(const QString& ticket);
    
    // 交易记录功能
    QList<MT5::TradeRecord> getTradeRecords(QDateTime from, QDateTime to);
    QList<MT5::TradeRecord> getTodayTradeRecords();
    
    // 异步交易功能 - 市价开仓
    void openMarketOrderAsync(const QString& symbol,
                              MT5::Direction direction,
                              double volume,
                              double stopLoss = 0.0,
                              double takeProfit = 0.0,
                              const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 限价开仓
    void openLimitOrderAsync(const QString& symbol,
                             MT5::Direction direction,
                             double volume,
                             double price,
                             double stopLoss = 0.0,
                             double takeProfit = 0.0,
                             MT5::ExpirationType expirationType = MT5::ExpirationType::GTC,
                             const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 止损开仓
    void openStopOrderAsync(const QString& symbol,
                           MT5::Direction direction,
                           double volume,
                           double price,
                           double stopLoss = 0.0,
                           double takeProfit = 0.0,
                           MT5::ExpirationType expirationType = MT5::ExpirationType::GTC,
                           const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 平仓
    void closeOrderAsync(const QString& ticket,
                        double volume = 0.0,
                        const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 平多单
    void closeBuyOrdersAsync(const QString& symbol = "",
                            const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 平空单
    void closeSellOrdersAsync(const QString& symbol = "",
                             const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 一键平仓
    void closeAllOrdersAsync(const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 挂单
    void placePendingOrderAsync(const QString& symbol,
                               MT5::OrderType orderType,
                               MT5::Direction direction,
                               double volume,
                               double price,
                               double stopLoss = 0.0,
                               double takeProfit = 0.0,
                               MT5::ExpirationType expirationType = MT5::ExpirationType::GTC,
                               const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 修改订单
    void modifyOrderAsync(const QString& ticket,
                         double price,
                         double stopLoss = 0.0,
                         double takeProfit = 0.0,
                         const MT5::TradeCallback& callback = nullptr);
    
    // 异步交易功能 - 取消订单
    void cancelOrderAsync(const QString& ticket,
                         const MT5::TradeCallback& callback = nullptr);
    
    // 历史数据功能
    QList<MT5::MarketData> getHistoricalData(const QString& symbol,
                                            const QString& timeFrame,
                                            QDateTime from,
                                            QDateTime to);

signals:
    // 连接状态信号
    void connected();
    void disconnected();
    
    // 账户信息更新信号
    void accountInfoUpdated(const MT5::AccountInfo& info);
    
    // 行情数据更新信号
    void marketDataUpdated(const MT5::MarketData& data);
    
    // 持仓信息更新信号
    void positionsUpdated(const QList<MT5::PositionInfo>& positions);
    
    // 订单信息更新信号
    void ordersUpdated(const QList<MT5::OrderInfo>& orders);
    
    // 交易记录更新信号
    void tradeRecordsUpdated(const QList<MT5::TradeRecord>& records);
    
    // 错误信号
    void errorOccurred(int errorCode, const QString& errorMessage);
    
    // 内部信号 - 用于线程间通信
    void internalConnect(const QString& server, int account, const QString& password, bool isDemo);
    void internalDisconnect();
    void internalUpdateData();

private slots:
    // 内部槽函数
    void onConnect(const QString& server, int account, const QString& password, bool isDemo);
    void onDisconnect();
    void onUpdateData();
    
    // 异步交易槽函数 - 这些槽函数在当前实现中未使用
    // 异步操作直接在async函数中使用QtConcurrent::run实现

private:
    // 内部数据更新函数
    void updateAccountInfo();
    void updateMarketData();
    void updatePositions();
    void updateOrders();
    
    // 内部交易执行函数
    MT5::TradeResult executeOpenMarketOrder(const QString& symbol,
                                           MT5::Direction direction,
                                           double volume,
                                           double stopLoss,
                                           double takeProfit);
    
    MT5::TradeResult executeOpenLimitOrder(const QString& symbol,
                                          MT5::Direction direction,
                                          double volume,
                                          double price,
                                          double stopLoss,
                                          double takeProfit,
                                          MT5::ExpirationType expirationType);
    
    MT5::TradeResult executeCloseOrder(const QString& ticket, double volume);
    MT5::TradeResult executeCloseAllOrders();
    
    // 线程安全的数据访问
    mutable QMutex m_mutex;
    
    // 连接状态
    bool m_isConnected;
    QString m_server;
    int m_account;
    
    // 内部数据缓存
    MT5::AccountInfo m_accountInfo;
    QMap<QString, MT5::MarketData> m_marketDataCache;
    QList<MT5::PositionInfo> m_positionsCache;
    QList<MT5::OrderInfo> m_ordersCache;
    QList<MT5::TradeRecord> m_tradeRecordsCache;
    
    // 订阅的行情符号
    QSet<QString> m_subscribedSymbols;
    
    // 数据更新定时器
    QTimer* m_updateTimer;
    
    // 工作线程
    QThread* m_workerThread;
};

#endif // MT5CONNECTOR_H
