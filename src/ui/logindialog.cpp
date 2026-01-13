#include "logindialog.h"
#include <QIntValidator>
#include <QMessageBox>

LoginDialog::LoginDialog(QWidget *parent) : QDialog(parent) {
  initUI();
  initConnections();
}

LoginDialog::~LoginDialog() {}

QString LoginDialog::server() const { return m_serverEdit->text().trimmed(); }

int LoginDialog::account() const { return m_accountEdit->text().toInt(); }

QString LoginDialog::password() const { return m_passwordEdit->text(); }

bool LoginDialog::isDemo() const { return m_demoCheckBox->isChecked(); }

void LoginDialog::onLoginButtonClicked() {
  // 验证输入
  if (m_serverEdit->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "登录失败", "请输入服务器地址");
    return;
  }

  if (m_accountEdit->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "登录失败", "请输入账户号码");
    return;
  }

  if (m_passwordEdit->text().isEmpty()) {
    QMessageBox::warning(this, "登录失败", "请输入密码");
    return;
  }

  // 验证账户号码是否为数字
  bool ok;
  m_accountEdit->text().toInt(&ok);
  if (!ok) {
    QMessageBox::warning(this, "登录失败", "账户号码必须是数字");
    return;
  }

  // 验证通过，接受对话框
  accept();
}

void LoginDialog::onCancelButtonClicked() {
  // 拒绝对话框
  reject();
}

void LoginDialog::initUI() {
  // 设置窗口标题
  setWindowTitle("MT5登录");
  setFixedSize(400, 400);

  // 创建主布局
  m_mainLayout = new QVBoxLayout(this);
  m_mainLayout->setSpacing(20);
  m_mainLayout->setContentsMargins(20, 20, 20, 20);

  // 服务器输入
  m_serverLabel = new QLabel("服务器：");
  m_serverEdit = new QLineEdit();
  m_serverEdit->setPlaceholderText("请输入MT5服务器地址");
  m_serverEdit->setMinimumHeight(30);
  m_mainLayout->addWidget(m_serverLabel);
  m_mainLayout->addWidget(m_serverEdit);

  // 账户输入
  m_accountLabel = new QLabel("账户：");
  m_accountEdit = new QLineEdit();
  m_accountEdit->setValidator(new QIntValidator(0, 9999999, this));
  m_accountEdit->setPlaceholderText("请输入MT5账户号码");
  m_accountEdit->setMinimumHeight(30);
  m_mainLayout->addWidget(m_accountLabel);
  m_mainLayout->addWidget(m_accountEdit);

  // 密码输入
  m_passwordLabel = new QLabel("密码：");
  m_passwordEdit = new QLineEdit();
  m_passwordEdit->setEchoMode(QLineEdit::Password);
  m_passwordEdit->setPlaceholderText("请输入MT5密码");
  m_passwordEdit->setMinimumHeight(30);
  m_mainLayout->addWidget(m_passwordLabel);
  m_mainLayout->addWidget(m_passwordEdit);

  // 模拟账户选项
  m_demoCheckBox = new QCheckBox("模拟账户");
  m_demoCheckBox->setChecked(true); // 默认选择模拟账户
  m_mainLayout->addWidget(m_demoCheckBox);

  // 创建按钮布局
  m_buttonLayout = new QHBoxLayout();
  m_buttonLayout->setSpacing(10);

  // 登录按钮
  m_loginButton = new QPushButton("登录");
  m_loginButton->setStyleSheet(
      "QPushButton { background-color: #4CAF50; color: white; font-size: 14px; "
      "font-weight: bold; padding: 10px 25px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #45a049; }");
  m_loginButton->setDefault(true);
  m_loginButton->setMinimumHeight(35);
  m_buttonLayout->addWidget(m_loginButton);

  // 取消按钮
  m_cancelButton = new QPushButton("取消");
  m_cancelButton->setStyleSheet(
      "QPushButton { background-color: #f44336; color: white; font-size: 14px; "
      "font-weight: bold; padding: 10px 25px; border-radius: 4px; } "
      "QPushButton:hover { background-color: #da190b; }");
  m_cancelButton->setMinimumHeight(35);
  m_buttonLayout->addWidget(m_cancelButton);

  m_mainLayout->addLayout(m_buttonLayout);
}

void LoginDialog::initConnections() {
  // 连接按钮信号
  connect(m_loginButton, &QPushButton::clicked, this,
          &LoginDialog::onLoginButtonClicked);
  connect(m_cancelButton, &QPushButton::clicked, this,
          &LoginDialog::onCancelButtonClicked);
}
