#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog() override;
    
    // 获取登录信息
    QString server() const;
    int account() const;
    QString password() const;
    bool isDemo() const;

private slots:
    // 登录按钮槽
    void onLoginButtonClicked();
    
    // 取消按钮槽
    void onCancelButtonClicked();

private:
    // 初始化UI组件
    void initUI();
    
    // 初始化信号连接
    void initConnections();

private:
    // UI组件
    QVBoxLayout* m_mainLayout;
    
    // 服务器输入
    QLabel* m_serverLabel;
    QLineEdit* m_serverEdit;
    
    // 账户输入
    QLabel* m_accountLabel;
    QLineEdit* m_accountEdit;
    
    // 密码输入
    QLabel* m_passwordLabel;
    QLineEdit* m_passwordEdit;
    
    // 模拟账户选项
    QCheckBox* m_demoCheckBox;
    
    // 按钮
    QHBoxLayout* m_buttonLayout;
    QPushButton* m_loginButton;
    QPushButton* m_cancelButton;
};

#endif // LOGINDIALOG_H
