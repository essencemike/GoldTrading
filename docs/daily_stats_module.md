# 当日统计信息模块设计

## 1. 模块概述

当日统计信息模块用于展示用户当天的交易统计数据，时间以北京时间为主。该模块提供直观的统计信息，帮助用户了解当日交易情况，包括交易手数、盈亏状况、交易笔数等关键指标。

## 2. 界面设计

### 2.1 统计信息面板

**布局结构：**
```
┌─────────────────────────────────────────────────────────────────────────────┐
│                              当日统计信息                                   │
│  ┌───────────────────────────────────────────────────────────────────────┐  │
│  │                          统计概览区域                                   │  │
│  │  ┌─────────────┬─────────────┬─────────────┬─────────────┬─────────────┐  │  │
│  │  │  交易手数    │  当日盈亏    │  盈利笔数    │  亏损笔数    │  盈亏比例    │  │  │
│  │  ├─────────────┼─────────────┼─────────────┼─────────────┼─────────────┤  │  │
│  │  │    12.5     │  +$2,580    │      8      │      5      │   61.5%     │  │  │
│  │  └─────────────┴─────────────┴─────────────┴─────────────┴─────────────┘  │  │
│  │                                                                         │  │
│  │                          详细统计区域                                   │  │
│  │  ┌─────────────────────────────────────────────────────────────────┐     │  │
│  │  │  最大盈利: +$850          │  最大亏损: -$320                     │     │  │
│  │  │  平均盈利: +$322.50       │  平均亏损: -$185.00                  │     │  │
│  │  │  盈利最大手数: 1.5        │  亏损最大手数: 1.0                   │     │  │
│  │  └─────────────────────────────────────────────────────────────────┘     │  │
│  └───────────────────────────────────────────────────────────────────────┘  │
│  ┌───────────────────────────────────────────────────────────────────────┐  │
│  │                          交易明细区域                                   │  │
│  │  ┌─────────────────────────────────────────────────────────────────┐     │  │
│  │  │  时间      │  方向  │  手数  │  开仓价格  │  平仓价格  │  盈亏    │     │  │
│  │  ├─────────────────────────────────────────────────────────────────┤     │  │
│  │  │  09:30:25 │  多    │  0.5   │  1935.20   │  1938.50   │ +$165    │     │  │
│  │  │  10:15:42 │  空    │  1.0   │  1938.00   │  1934.80   │ +$320    │     │  │
│  │  │  14:22:18 │  多    │  0.5   │  1935.00   │  1933.50   │ -$75     │     │  │
│  │  │  ...      │  ...   │  ...   │  ...       │  ...       │ ...      │     │  │
│  │  └─────────────────────────────────────────────────────────────────┘     │  │
│  └───────────────────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 2.2 设计要点

- **统计概览区域**：使用卡片式布局，每个统计项独立显示，关键指标（如当日盈亏）使用醒目颜色（盈利绿色，亏损红色）
- **详细统计区域**：使用文本列表形式展示更多统计指标，不使用图表
- **交易明细区域**：使用表格形式展示当日所有交易记录，支持排序和筛选
- **时间显示**：所有时间以北京时间为主，精确到秒

## 3. 功能设计

### 3.1 统计指标

| 指标名称 | 计算方式                                        | 显示格式                           |
| -------- | ----------------------------------------------- | ---------------------------------- |
| 交易手数 | 当日所有开仓手数之和                            | 数字（如：12.5）                   |
| 当日盈亏 | 当日所有平仓订单的盈亏之和 + 当前持仓的浮动盈亏 | 货币格式（如：+$2,580 或 -$1,230） |
| 盈利笔数 | 当日盈利订单的数量                              | 数字（如：8）                      |
| 亏损笔数 | 当日亏损订单的数量                              | 数字（如：5）                      |
| 盈亏比例 | (盈利笔数 / 总交易笔数) × 100%                  | 百分比（如：61.5%）                |

### 3.2 数据计算逻辑

#### 3.2.1 交易手数计算

```cpp
double calculateTotalVolume(const QList<TradeRecord>& trades) {
    double totalVolume = 0.0;
    for (const auto& trade : trades) {
        if (isToday(trade.openTime, TimeZone::BEIJING)) {
            totalVolume += trade.volume;
        }
    }
    return totalVolume;
}
```

#### 3.2.2 当日盈亏计算

```cpp
double calculateDailyProfit(const QList<TradeRecord>& closedTrades, const QList<PositionInfo>& positions) {
    double closedProfit = 0.0;
    double floatingProfit = 0.0;
    
    // 计算已平仓订单的盈亏
    for (const auto& trade : closedTrades) {
        if (isToday(trade.closeTime, TimeZone::BEIJING)) {
            closedProfit += trade.profit;
        }
    }
    
    // 计算当前持仓的浮动盈亏
    for (const auto& position : positions) {
        floatingProfit += position.profit;
    }
    
    return closedProfit + floatingProfit;
}
```

#### 3.2.3 盈利/亏损笔数计算

```cpp
void calculateTradeCounts(const QList<TradeRecord>& trades, int& winCount, int& lossCount) {
    winCount = 0;
    lossCount = 0;
    
    for (const auto& trade : trades) {
        if (isToday(trade.closeTime, TimeZone::BEIJING)) {
            if (trade.profit > 0) {
                winCount++;
            } else if (trade.profit < 0) {
                lossCount++;
            }
        }
    }
}
```

#### 3.2.4 盈亏比例计算

```cpp
double calculateWinRate(int winCount, int lossCount) {
    int totalCount = winCount + lossCount;
    if (totalCount == 0) {
        return 0.0;
    }
    return (static_cast<double>(winCount) / totalCount) * 100.0;
}
```

## 4. 数据结构设计

### 4.1 交易记录

```cpp
struct TradeRecord {
    QString ticket;             // 订单编号
    QString symbol;             // 交易品种
    double volume;              // 交易手数
    QString direction;          // 交易方向（多/空）
    double openPrice;           // 开仓价格
    QDateTime openTime;         // 开仓时间
    double closePrice;          // 平仓价格
    QDateTime closeTime;        // 平仓时间
    double profit;              // 盈亏金额
    QString comment;            // 备注
};
```

### 4.2 当日统计信息

```cpp
struct DailyStats {
    QDate date;                // 统计日期（北京时间）
    double totalVolume;        // 当日交易总手数
    double totalProfit;        // 当日总盈亏
    int winTrades;             // 盈利笔数
    int lossTrades;            // 亏损笔数
    double winRate;            // 盈亏比例（百分比）
    QList<TradeRecord> trades; // 当日交易明细
};
```

## 5. 时间处理

### 5.1 北京时间转换

```cpp
// 获取当前北京时间
QDateTime getBeijingTime() {
    QDateTime now = QDateTime::currentDateTime();
    QTimeZone beijingTimeZone("Asia/Shanghai");
    return now.toTimeZone(beijingTimeZone);
}

// 判断时间是否为当天（北京时间）
bool isToday(const QDateTime& time, TimeZone timeZone) {
    QDateTime beijingTime = time;
    if (timeZone != TimeZone::BEIJING) {
        QTimeZone beijingTimeZone("Asia/Shanghai");
        beijingTime = time.toTimeZone(beijingTimeZone);
    }
    
    QDateTime currentBeijingTime = getBeijingTime();
    return beijingTime.date() == currentBeijingTime.date();
}
```

### 5.2 时间范围获取

```cpp
// 获取当天的时间范围（北京时间）
QPair<QDateTime, QDateTime> getTodayTimeRange() {
    QDateTime now = getBeijingTime();
    QDateTime startOfDay = QDateTime(now.date(), QTime(0, 0, 0), QTimeZone("Asia/Shanghai"));
    QDateTime endOfDay = QDateTime(now.date(), QTime(23, 59, 59), QTimeZone("Asia/Shanghai"));
    return qMakePair(startOfDay, endOfDay);
}
```

## 6. MT5接口集成

### 6.1 获取交易记录

```cpp
// 获取当日交易记录
QList<TradeRecord> getTodayTrades() {
    QList<TradeRecord> todayTrades;
    
    // 获取所有交易记录
    QList<TradeRecord> allTrades = MT5Connector::getInstance()->getAllTrades();
    
    // 筛选当天的交易记录（北京时间）
    for (const auto& trade : allTrades) {
        if (isToday(trade.closeTime, TimeZone::MT5)) {
            todayTrades.append(trade);
        }
    }
    
    return todayTrades;
}
```

### 6.2 更新统计信息

```cpp
// 更新当日统计信息
DailyStats updateDailyStats() {
    DailyStats stats;
    stats.date = getBeijingTime().date();
    
    // 获取当日交易记录
    QList<TradeRecord> todayTrades = getTodayTrades();
    stats.trades = todayTrades;
    
    // 获取当前持仓
    QList<PositionInfo> positions = MT5Connector::getInstance()->getPositions();
    
    // 计算统计指标
    stats.totalVolume = calculateTotalVolume(todayTrades);
    stats.totalProfit = calculateDailyProfit(todayTrades, positions);
    calculateTradeCounts(todayTrades, stats.winTrades, stats.lossTrades);
    stats.winRate = calculateWinRate(stats.winTrades, stats.lossTrades);
    
    return stats;
}
```

## 7. 统计信息展示优化

### 7.1 指标排序与分组

- 将相关统计指标分组展示，提高信息密度
- 按重要性排序：盈亏金额 > 交易手数 > 盈亏比例 > 其他指标
- 使用不同字体大小区分重要程度

### 7.2 盈亏明细列表

- 按时间倒序展示最近的盈亏记录
- 每行显示交易时间、方向、手数、盈亏金额
- 盈利记录使用绿色字体，亏损记录使用红色字体

### 7.3 时间周期切换

- 支持切换查看今日、昨日、本周、本月统计
- 每个时间周期的统计信息以文本形式展示
- 提供时间范围自定义选项

## 8. 交互设计

### 8.1 实时更新

- 统计信息每1分钟自动更新一次
- 用户可手动点击"刷新"按钮更新统计信息
- 交易操作完成后立即更新统计信息

### 8.2 数据筛选

- 支持按交易方向筛选（多单/空单）
- 支持按时间范围筛选（当天的某个时间段）
- 支持按盈亏状态筛选（盈利/亏损）

### 8.3 数据导出

- 支持将当日统计信息导出为Excel文件
- 支持将交易明细导出为CSV文件

## 9. 性能优化

### 9.1 数据缓存

- 缓存当日交易记录，减少对MT5接口的请求次数
- 缓存计算结果，避免重复计算

### 9.2 批量处理

- 批量获取交易记录，减少网络请求次数
- 批量计算统计指标，提高计算效率

### 9.3 延迟加载

- 交易明细表格采用延迟加载策略，只加载当前可见区域的数据
- 统计数据按需计算，减少内存占用

## 10. 测试策略

### 10.1 功能测试

- 测试统计指标计算是否准确
- 测试时间处理是否正确（北京时间）
- 测试数据筛选功能是否正常

### 10.2 性能测试

- 测试统计信息更新速度
- 测试大量交易记录下的性能表现

### 10.3 边界测试

- 测试无交易记录时的显示
- 测试所有交易都盈利的情况
- 测试所有交易都亏损的情况

### 10.4 时间测试

- 测试北京时间转换是否正确
- 测试跨时区交易记录的统计是否准确
- 测试当天结束时的统计信息更新是否正常