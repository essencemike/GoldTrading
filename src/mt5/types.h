#ifndef MT5_TYPES_H
#define MT5_TYPES_H

#include <QDateTime>
#include <QList>
#include <QString>

namespace MT5 {
// 订单类型枚举
enum class OrderType {
  MARKET,       // 市价单
  LIMIT,        // 限价单
  STOP,         // 止损单
  TAKE_PROFIT,  // 止盈单
  STOP_LIMIT,   // 止损限价单
  TRAILING_STOP // 追踪止损单
};

// 交易方向枚举
enum class Direction {
  None, // 无方向
  Buy,  // 买入
  Sell  // 卖出
};

// 订单状态枚举
enum class OrderStatus {
  PENDING,   // 待成交
  FILLED,    // 已成交
  CLOSED,    // 已平仓
  CANCELLED, // 已取消
  REJECTED,  // 已拒绝
  EXPIRED    // 已过期
};

// 有效期类型枚举
enum class ExpirationType {
  GTC, // 取消前有效
  IOC, // 立即成交否则取消
  FOK, // 全部成交否则取消
  DAY  // 当日有效
};

// 账户信息结构
struct AccountInfo {
  QString accountName; // 账户名称
  int accountNumber;   // 账户号码
  QString serverName;  // 服务器名称
  double balance;      // 账户余额
  double equity;       // 账户净值
  double freeMargin;   // 可用保证金
  double marginLevel;  // 保证金水平
  double marginUsed;   // 已用保证金
  double profit;       // 浮动盈亏
  QString currency;    // 账户货币
};

// 行情数据结构
struct MarketData {
  QString symbol;  // 交易品种
  double bidPrice; // 买价
  double askPrice; // 卖价
        double lastPrice;        // 最新成交价
        double highPrice;        // 最高价
        double lowPrice;         // 最低价
        double volume;           // 成交量
        QDateTime timestamp;     // 时间戳
    };
    
    // 持仓信息结构
    struct PositionInfo
    {
        QString ticket;          // 订单编号
        QString symbol;          // 交易品种
        double volume;           // 持仓手数
        Direction direction;     // 持仓方向
        double openPrice;        // 开仓价格
        double currentPrice;     // 当前价格
        double profit;           // 浮动盈亏
        double stopLoss;         // 止损价格
        double takeProfit;       // 止盈价格
        QDateTime openTime;      // 开仓时间
    };
    
    // 订单信息结构
    struct OrderInfo
    {
        QString ticket;          // 订单编号
        QString symbol;          // 交易品种
        OrderType orderType;     // 订单类型
        Direction direction;     // 交易方向
        double volume;           // 订单手数
        double price;            // 订单价格
        double stopLoss;         // 止损价格
        double takeProfit;       // 止盈价格
        OrderStatus status;      // 订单状态
        ExpirationType expirationType; // 有效期类型
        QDateTime createTime;    // 创建时间
        QDateTime executeTime;   // 执行时间
    };
    
    // 交易记录结构
    struct TradeRecord
    {
        QString ticket;          // 订单编号
        QString symbol;          // 交易品种
        double volume;           // 交易手数
        Direction direction;     // 交易方向
        double openPrice;        // 开仓价格
        QDateTime openTime;      // 开仓时间
        double closePrice;       // 平仓价格
        QDateTime closeTime;     // 平仓时间
        double profit;           // 盈亏金额
        QString comment;         // 备注
    };
    
    // 下单请求结构
    struct OrderRequest
    {
        QString symbol;          // 交易品种
        OrderType orderType;     // 订单类型
        Direction direction;     // 交易方向
        double volume;           // 交易手数
        double price;            // 订单价格
        double stopLoss;         // 止损价格
        double takeProfit;       // 止盈价格
        ExpirationType expirationType; // 有效期类型
    };
    
    // 平仓请求结构
    struct CloseOrderRequest
    {
        QString ticket;          // 订单编号
        double volume;           // 平仓手数
        double price;            // 平仓价格
    };
    
    // 交易结果结构
    struct TradeResult
    {
        bool success;            // 交易是否成功
        QString ticket;          // 订单编号
        int errorCode;           // 错误代码
        QString errorMessage;    // 错误信息
        QDateTime executeTime;   // 执行时间
    };
    
    // 交易结果回调函数类型
    typedef std::function<void(const TradeResult& result)> TradeCallback;
}

#endif // MT5_TYPES_H
