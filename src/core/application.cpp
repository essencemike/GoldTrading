#include "application.h"
#include "src/mt5/mt5connector.h"
// #include "src/analysis/analysisengine.h"
// #include "src/stats/dailystats.h"
#include <QDebug>

// 初始化单例实例
Application *Application::s_instance = nullptr;

Application::Application(QObject *parent)
    : QObject(parent), m_initialized(false) {}

Application *Application::getInstance() {
  if (!s_instance) {
    s_instance = new Application();
  }
  return s_instance;
}

bool Application::initialize() {
  if (m_initialized) {
    return true;
  }

  qInfo() << "Initializing London Gold Trading Software...";

  try {
    // 初始化MT5连接模块
    qInfo() << "Initializing MT5 connector...";
    m_mt5Connector.reset(new MT5Connector(this));

    // 初始化分析引擎（暂时注释）
    // qInfo() << "Initializing analysis engine...";
    // m_analysisEngine.reset(new AnalysisEngine(this));

    // 初始化当日统计模块（暂时注释）
    // qInfo() << "Initializing daily stats module...";
    // m_dailyStats.reset(new DailyStats(this));

    // 建立信号连接
    connect(m_mt5Connector.get(), &MT5Connector::connected, this,
            &Application::mt5Connected);
    connect(m_mt5Connector.get(), &MT5Connector::disconnected, this,
            &Application::mt5Disconnected);

    m_initialized = true;
    qInfo() << "Application initialized successfully!";

    emit initialized();
    return true;
  } catch (const std::exception &e) {
    qCritical() << "Failed to initialize application:" << e.what();
    return false;
  }
}

void Application::shutdown() {
  if (!m_initialized) {
    return;
  }

  qInfo() << "Shutting down application...";

  // 关闭核心模块
  // if (m_analysisEngine) {
  //     m_analysisEngine.reset();
  // }

  if (m_mt5Connector) {
    m_mt5Connector->disconnect();
    m_mt5Connector.reset();
  }

  // if (m_dailyStats) {
  //     m_dailyStats.reset();
  // }

  m_initialized = false;
  qInfo() << "Application shutdown completed!";

  emit shutdownCompleted();
}

MT5Connector *Application::getMT5Connector() { return m_mt5Connector.get(); }

// AnalysisEngine *Application::getAnalysisEngine() {
//   return m_analysisEngine.get();
// }

// DailyStats *Application::getDailyStats() { return m_dailyStats.get(); }

bool Application::isInitialized() const { return m_initialized; }
