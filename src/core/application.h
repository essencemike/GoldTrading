#ifndef APPLICATION_H
#define APPLICATION_H

#include <QObject>
#include <memory>

// Include the full headers
#include "src/mt5/mt5connector.h"
// class AnalysisEngine;
// class DailyStats;

class Application : public QObject {
  Q_OBJECT

public:
  // 获取单例实例
  static Application *getInstance();

  // 初始化应用程序
  bool initialize();

  // 关闭应用程序
  void shutdown();

  // 获取MT5连接模块
  MT5Connector *getMT5Connector();

  // 获取分析引擎
  // AnalysisEngine* getAnalysisEngine();

  // 获取当日统计模块
  // DailyStats* getDailyStats();

  // 获取当前应用状态
  bool isInitialized() const;

signals:
  // 应用程序状态变化信号
  void initialized();
  void shutdownCompleted();

  // 连接状态变化信号
  void mt5Connected();
  void mt5Disconnected();

private:
  // 私有构造函数
  Application(QObject *parent = nullptr);

  // 禁止拷贝和赋值
  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  // 应用程序状态
  bool m_initialized;

  // 核心模块
  std::unique_ptr<MT5Connector> m_mt5Connector;
  // std::unique_ptr<AnalysisEngine> m_analysisEngine;
  // std::unique_ptr<DailyStats> m_dailyStats;

  // 单例实例
  static Application *s_instance;
};

#endif // APPLICATION_H
