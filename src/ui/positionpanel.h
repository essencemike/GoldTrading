#ifndef POSITIONPANEL_H
#define POSITIONPANEL_H

#include "src/mt5/mt5connector.h"
#include "src/mt5/types.h"
#include <QGroupBox>
#include <QPushButton>
#include <QStandardItemModel>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>

class PositionPanel : public QWidget {
  Q_OBJECT

public:
  explicit PositionPanel(QWidget *parent = nullptr);
  ~PositionPanel() override;

  // 初始化面板
  void initialize();

  // 设置MT5连接
  void setMT5Connector(MT5Connector *connector);

  // 更新持仓信息
  void updatePositions(const QList<MT5::PositionInfo> &positions);

signals:
  // 订单执行结果信号
  void orderExecuted(bool success, const QString &message);

private slots:
  // 表格双击槽
  void onPositionTableDoubleClicked(const QModelIndex &index);

private:
  // 初始化UI组件
  void initUI();

  // 初始化信号连接
  void initConnections();

  // 加载持仓信息
  void loadPositions();

  // 执行平仓操作（异步）
  void executeClose(const QString &ticket, double volume = 0);

private:
  // UI组件
  QVBoxLayout *m_mainLayout;

  // 持仓信息表格
  QGroupBox *m_positionsGroup;
  QTableView *m_positionsTable;
  QStandardItemModel *m_positionsModel;

  // MT5连接
  MT5Connector *m_mt5Connector;

  // 当前持仓列表
  QList<MT5::PositionInfo> m_currentPositions;
};

#endif // POSITIONPANEL_H
