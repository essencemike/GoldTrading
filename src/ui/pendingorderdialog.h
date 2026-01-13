#ifndef PENDINGORDERDIALOG_H
#define PENDINGORDERDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QCheckBox>
#include "src/mt5/types.h"
#include "src/mt5/mt5connector.h"

class PendingOrderDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PendingOrderDialog(QWidget *parent = nullptr);
    ~PendingOrderDialog() override;
    
    // 设置MT5连接
    void setMT5Connector(MT5Connector* connector);
    
    // 设置默认品种
    void setDefaultSymbol(const QString& symbol);

signals:
    // 订单执行结果信号
    void orderExecuted(bool success, const QString& message);

private slots:
    // 确认按钮槽
    void onOkButtonClicked();
    
    // 取消按钮槽
    void onCancelButtonClicked();
    
    // 挂单类型变化槽
    void onOrderTypeChanged(int index);

private:
    // 初始化UI组件
    void initUI();
    
    // 初始化信号连接
    void initConnections();
    
    // 执行挂单操作（异步）
    void executePendingOrder();

private:
    // UI组件
    QVBoxLayout* m_mainLayout;
    
    // 基本信息组
    QGroupBox* m_basicInfoGroup;
    QComboBox* m_symbolComboBox;
    QComboBox* m_orderTypeComboBox;
    QComboBox* m_volumeComboBox;
    
    // 价格信息组
    QGroupBox* m_priceInfoGroup;
    QLineEdit* m_priceEdit;
    QLineEdit* m_stopLossEdit;
    QLineEdit* m_takeProfitEdit;
    
    // 有效期组
    QGroupBox* m_expiryGroup;
    QDateTimeEdit* m_expiryDateTimeEdit;
    QCheckBox* m_goodTillCanceledCheckBox;
    
    // 按钮组
    QHBoxLayout* m_buttonLayout;
    QPushButton* m_okButton;
    QPushButton* m_cancelButton;
    
    // MT5连接
    MT5Connector* m_mt5Connector;
    
    // 当前市场数据
    MT5::MarketData m_currentMarketData;
};

#endif // PENDINGORDERDIALOG_H
