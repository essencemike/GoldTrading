#include "pendingorderdialog.h"
#include <QHBoxLayout>
#include <QGridLayout>
#include <QCheckBox>
#include <QDoubleValidator>
#include <QMessageBox>

PendingOrderDialog::PendingOrderDialog(QWidget *parent)
    : QDialog(parent)
    , m_mt5Connector(nullptr)
{
    initUI();
    initConnections();
    
    // 设置默认值
    m_symbolComboBox->setCurrentText("XAUUSD");
    m_volumeComboBox->setCurrentText("0.1");
    m_stopLossEdit->setText("0");
    m_takeProfitEdit->setText("0");
    m_goodTillCanceledCheckBox->setChecked(true);
    m_expiryDateTimeEdit->setDateTime(QDateTime::currentDateTime().addDays(1));
    m_expiryDateTimeEdit->setEnabled(false);
}

PendingOrderDialog::~PendingOrderDialog()
{
}

void PendingOrderDialog::setMT5Connector(MT5Connector* connector)
{
    m_mt5Connector = connector;
}

void PendingOrderDialog::setDefaultSymbol(const QString& symbol)
{
    m_symbolComboBox->setCurrentText(symbol);
}

void PendingOrderDialog::onOkButtonClicked()
{
    // 验证输入
    if (m_priceEdit->text().isEmpty() || m_priceEdit->text().toDouble() <= 0)
    {
        QMessageBox::warning(this, "参数错误", "请输入有效的挂单价格");
        return;
    }
    
    // 执行挂单操作
    executePendingOrder();
}

void PendingOrderDialog::onCancelButtonClicked()
{
    // 关闭对话框
    reject();
}

void PendingOrderDialog::onOrderTypeChanged(int index)
{
    // 根据挂单类型变化更新界面提示
    QString orderType = m_orderTypeComboBox->currentText();
    QString priceLabelText;
    
    if (orderType.contains("Limit"))
        priceLabelText = "限价：";
    else if (orderType.contains("Stop"))
        priceLabelText = "止损：";
    
    // 更新价格标签
    QGridLayout* priceLayout = qobject_cast<QGridLayout*>(m_priceInfoGroup->layout());
    if (priceLayout && priceLayout->itemAtPosition(0, 0))
    {
        QLabel* priceLabel = qobject_cast<QLabel*>(priceLayout->itemAtPosition(0, 0)->widget());
        if (priceLabel)
            priceLabel->setText(priceLabelText);
    }
}

void PendingOrderDialog::initUI()
{
    // 设置对话框标题
    setWindowTitle("挂单操作");
    
    // 设置对话框大小
    setMinimumSize(400, 500);
    
    // 创建主布局
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(15);
    m_mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 创建基本信息组
    m_basicInfoGroup = new QGroupBox("基本信息");
    m_basicInfoGroup->setStyleSheet("QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; border-radius: 4px; padding: 10px; }");
    
    QGridLayout* basicLayout = new QGridLayout(m_basicInfoGroup);
    basicLayout->setSpacing(10);
    
    // 品种选择
    QLabel* symbolLabel = new QLabel("品种：");
    m_symbolComboBox = new QComboBox();
    m_symbolComboBox->addItem("XAUUSD");
    m_symbolComboBox->addItem("XAGUSD");
    basicLayout->addWidget(symbolLabel, 0, 0);
    basicLayout->addWidget(m_symbolComboBox, 0, 1);
    
    // 挂单类型选择
    QLabel* orderTypeLabel = new QLabel("挂单类型：");
    m_orderTypeComboBox = new QComboBox();
    m_orderTypeComboBox->addItem("Buy Limit", QVariant::fromValue(MT5::OrderType::LIMIT));
    m_orderTypeComboBox->addItem("Sell Limit", QVariant::fromValue(MT5::OrderType::LIMIT));
    m_orderTypeComboBox->addItem("Buy Stop", QVariant::fromValue(MT5::OrderType::STOP));
    m_orderTypeComboBox->addItem("Sell Stop", QVariant::fromValue(MT5::OrderType::STOP));
    basicLayout->addWidget(orderTypeLabel, 1, 0);
    basicLayout->addWidget(m_orderTypeComboBox, 1, 1);
    
    // 手数选择
    QLabel* volumeLabel = new QLabel("手数：");
    m_volumeComboBox = new QComboBox();
    m_volumeComboBox->addItem("0.01");
    m_volumeComboBox->addItem("0.05");
    m_volumeComboBox->addItem("0.1");
    m_volumeComboBox->addItem("0.2");
    m_volumeComboBox->addItem("0.5");
    m_volumeComboBox->addItem("1.0");
    basicLayout->addWidget(volumeLabel, 2, 0);
    basicLayout->addWidget(m_volumeComboBox, 2, 1);
    
    m_mainLayout->addWidget(m_basicInfoGroup);
    
    // 创建价格信息组
    m_priceInfoGroup = new QGroupBox("价格信息");
    m_priceInfoGroup->setStyleSheet("QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; border-radius: 4px; padding: 10px; }");
    
    QGridLayout* priceLayout = new QGridLayout(m_priceInfoGroup);
    priceLayout->setSpacing(10);
    
    // 挂单价格
    QLabel* priceLabel = new QLabel("限价：");
    m_priceEdit = new QLineEdit();
    m_priceEdit->setValidator(new QDoubleValidator(0, 10000, 5, this));
    m_priceEdit->setPlaceholderText("请输入挂单价格");
    priceLayout->addWidget(priceLabel, 0, 0);
    priceLayout->addWidget(m_priceEdit, 0, 1);
    
    // 止损设置
    QLabel* stopLossLabel = new QLabel("止损：");
    m_stopLossEdit = new QLineEdit("0");
    m_stopLossEdit->setValidator(new QDoubleValidator(0, 10000, 5, this));
    priceLayout->addWidget(stopLossLabel, 1, 0);
    priceLayout->addWidget(m_stopLossEdit, 1, 1);
    
    // 止盈设置
    QLabel* takeProfitLabel = new QLabel("止盈：");
    m_takeProfitEdit = new QLineEdit("0");
    m_takeProfitEdit->setValidator(new QDoubleValidator(0, 10000, 5, this));
    priceLayout->addWidget(takeProfitLabel, 2, 0);
    priceLayout->addWidget(m_takeProfitEdit, 2, 1);
    
    m_mainLayout->addWidget(m_priceInfoGroup);
    
    // 创建有效期组
    m_expiryGroup = new QGroupBox("有效期");
    m_expiryGroup->setStyleSheet("QGroupBox { font-size: 14px; font-weight: bold; border: 1px solid #ddd; border-radius: 4px; padding: 10px; }");
    
    QVBoxLayout* expiryLayout = new QVBoxLayout(m_expiryGroup);
    
    // 有效期时间
    m_expiryDateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime().addDays(1));
    m_expiryDateTimeEdit->setCalendarPopup(true);
    expiryLayout->addWidget(m_expiryDateTimeEdit);
    
    // 永久有效复选框
    m_goodTillCanceledCheckBox = new QCheckBox("永久有效（Good Till Canceled）");
    expiryLayout->addWidget(m_goodTillCanceledCheckBox);
    
    m_mainLayout->addWidget(m_expiryGroup);
    
    // 创建按钮组
    m_buttonLayout = new QHBoxLayout();
    
    m_okButton = new QPushButton("确认");
    m_okButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 12px; padding: 8px 16px; border-radius: 4px; } QPushButton:hover { background-color: #45a049; }");
    m_buttonLayout->addWidget(m_okButton);
    
    m_cancelButton = new QPushButton("取消");
    m_cancelButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-size: 12px; padding: 8px 16px; border-radius: 4px; } QPushButton:hover { background-color: #da190b; }");
    m_buttonLayout->addWidget(m_cancelButton);
    
    m_mainLayout->addLayout(m_buttonLayout);
}

void PendingOrderDialog::initConnections()
{
    // 连接按钮信号
    connect(m_okButton, &QPushButton::clicked, this, &PendingOrderDialog::onOkButtonClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &PendingOrderDialog::onCancelButtonClicked);
    
    // 连接挂单类型变化信号
    connect(m_orderTypeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PendingOrderDialog::onOrderTypeChanged);
    
    // 连接永久有效复选框信号
    connect(m_goodTillCanceledCheckBox, &QCheckBox::toggled, [this](bool checked) {
        m_expiryDateTimeEdit->setEnabled(!checked);
    });
}

void PendingOrderDialog::executePendingOrder()
{
    if (!m_mt5Connector || !m_mt5Connector->isConnected())
    {
        // 模拟挂单操作
        emit orderExecuted(true, "模拟挂单成功");
        QMessageBox::information(this, "挂单成功", "模拟挂单成功");
        accept();
        return;
    }
    
    // 获取挂单参数
    QString symbol = m_symbolComboBox->currentText();
    MT5::OrderType orderType = m_orderTypeComboBox->currentData().value<MT5::OrderType>();
    double volume = m_volumeComboBox->currentText().toDouble();
    double price = m_priceEdit->text().toDouble();
    double sl = m_stopLossEdit->text().toDouble();
    double tp = m_takeProfitEdit->text().toDouble();
    
    // 计算有效期
    qint64 expiry = 0;
    if (!m_goodTillCanceledCheckBox->isChecked())
    {
        expiry = m_expiryDateTimeEdit->dateTime().toSecsSinceEpoch();
    }
    
    // 确定交易方向
    MT5::Direction direction;
    QString orderTypeText = m_orderTypeComboBox->currentText();
    if (orderTypeText.contains("Buy"))
    {
        direction = MT5::Direction::Buy;
    }
    else
    {
        direction = MT5::Direction::Sell;
    }
    
    // 执行异步挂单操作
    m_mt5Connector->placePendingOrderAsync(symbol, orderType, direction, volume, price, sl, tp, MT5::ExpirationType::GTC,
        [this](const MT5::TradeResult& result) {
            if (result.success)
            {
                emit orderExecuted(true, QString("挂单成功，订单号：%1").arg(result.ticket));
                QMessageBox::information(this, "挂单成功", QString("挂单成功，订单号：%1").arg(result.ticket));
                accept();
            }
            else
            {
                emit orderExecuted(false, result.errorMessage);
                QMessageBox::warning(this, "挂单失败", result.errorMessage);
            }
        });
}
