#include "ForgotPasswordWindow.h"
#include "signalbus.h"
#include <QMessageBox>
#include <QApplication>
#include <QDebug>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QResizeEvent>

const QRegularExpression ForgotPasswordWindow::PASSWORD_REGEX(R"(^.{6,}$)");

ForgotPasswordWindow::ForgotPasswordWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUI();
    setWindowTitle("重置密码");
    setMinimumSize(400, 500); // 非固定窗口，可以拖拽
}

ForgotPasswordWindow::~ForgotPasswordWindow()
{

}

void ForgotPasswordWindow::setupUI()
{
    // 创建中央窗口
    forgot_widget = new QWidget(this);
    // 设置为中央显示窗
    setCentralWidget(forgot_widget);

    // 主垂直布局
    forgot_widget_layout = new QVBoxLayout(forgot_widget);
    forgot_widget_layout->setSpacing(20);
    forgot_widget_layout->setContentsMargins(30, 30, 30, 30);

    // ==================== 新密码区域 ====================
    new_password_widget = new QWidget();
    new_password_widget_layout = new QHBoxLayout(new_password_widget);
    new_password_widget_layout->setContentsMargins(0, 0, 0, 0);

    new_password_label = new QLabel("新密码:");
    new_password_label->setFixedWidth(80);
    new_password_label->setStyleSheet("font-size: 14px; color: #333;");

    new_password_edit = new QLineEdit();
    new_password_edit->setPlaceholderText("请输入新密码");
    new_password_edit->setEchoMode(QLineEdit::Password);
    new_password_edit->setStyleSheet(
        "QLineEdit {"
        "    border: 1px solid #ced4da;"
        "    border-radius: 4px;"
        "    padding: 10px;"
        "    font-size: 14px;"
        "    background-color: #f8f9fa;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #4CAF50;"
        "    background-color: white;"
        "}"
        );

    new_password_widget_layout->addWidget(new_password_label);
    new_password_widget_layout->addWidget(new_password_edit);

    // ==================== 确认密码区域 ====================
    confirm_password_widget = new QWidget();
    confirm_password_widget_layout = new QHBoxLayout(confirm_password_widget);
    confirm_password_widget_layout->setContentsMargins(0, 0, 0, 0);

    confirm_password_label = new QLabel("确认密码:");
    confirm_password_label->setFixedWidth(80);
    confirm_password_label->setStyleSheet("font-size: 14px; color: #333;");

    confirm_password_edit = new QLineEdit();
    confirm_password_edit->setPlaceholderText("请再次输入新密码");
    confirm_password_edit->setEchoMode(QLineEdit::Password);
    confirm_password_edit->setStyleSheet(
        "QLineEdit {"
        "    border: 1px solid #ced4da;"
        "    border-radius: 4px;"
        "    padding: 10px;"
        "    font-size: 14px;"
        "    background-color: #f8f9fa;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #4CAF50;"
        "    background-color: white;"
        "}"
        );

    confirm_password_widget_layout->addWidget(confirm_password_label);
    confirm_password_widget_layout->addWidget(confirm_password_edit);

    // ==================== 邮箱区域 ====================
    email_widget = new QWidget();
    email_widget_layout = new QHBoxLayout(email_widget);
    email_widget_layout->setContentsMargins(0, 0, 0, 0);
    email_label = new QLabel("邮箱:");
    email_label->setFixedWidth(80);
    email_label->setStyleSheet("font-size: 14px; color: #333;");

    email_edit = new QLineEdit();
    email_edit->setPlaceholderText("请输入邮箱");
    email_edit->setStyleSheet(
        "QLineEdit {"
        "    border: 1px solid #ced4da;"
        "    border-radius: 4px;"
        "    padding: 10px;"
        "    font-size: 14px;"
        "    background-color: #f8f9fa;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #4CAF50;"
        "    background-color: white;"
        "}"
        );
    email_widget_layout->addWidget(email_label);
    email_widget_layout->addWidget(email_edit);

    // ==================== 验证码区域 ====================
    verification_code_widget = new QWidget();
    verification_code_widget_layout = new QHBoxLayout(verification_code_widget);
    verification_code_widget_layout->setContentsMargins(0, 0, 0, 0);

    verification_code_label = new QLabel("验证码");
    verification_code_label->setFixedWidth(80);
    verification_code_label->setStyleSheet("font-size: 14px; color: #333;");

    verification_code_edit = new QLineEdit();
    verification_code_edit->setPlaceholderText("请输入验证码");
    verification_code_edit->setStyleSheet(
        "QLineEdit {"
        "    border: 1px solid #ced4da;"
        "    border-radius: 4px;"
        "    padding: 10px;"
        "    font-size: 14px;"
        "    background-color: #f8f9fa;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #4CAF50;"
        "    background-color: white;"
        "}"
    );

    get_verification_code_ptn = new QPushButton("获取验证码");
    get_verification_code_ptn->setStyleSheet(
        "QPushButton {"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 12px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #3d8b40;"
        "}"
        "QPushButton:disabled {"
        "    background-color: #cccccc;"
        "    color: #666666;"
        "}"
        );
    verification_code_widget_layout->addWidget(verification_code_label);
    verification_code_widget_layout->addWidget(verification_code_edit);
    verification_code_widget_layout->addWidget(get_verification_code_ptn);

    // ==================== 按钮区域 ====================
    button_widget = new QWidget();
    button_widget_layout = new QHBoxLayout(button_widget);
    button_widget_layout->setContentsMargins(0, 0, 0, 0);
    button_widget_layout->setSpacing(20);

    confirm_btn = new QPushButton("确认");
    confirm_btn->setStyleSheet(
        "QPushButton {"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 12px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #3d8b40;"
        "}"
        "QPushButton:disabled {"
        "    background-color: #cccccc;"
        "    color: #666666;"
        "}"
        );

    cancel_btn = new QPushButton("取消");
    cancel_btn->setStyleSheet(
        "QPushButton {"
        "    background-color: #6c757d;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 12px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5a6268;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #545b62;"
        "}"
        );

    button_widget_layout->addWidget(confirm_btn);
    button_widget_layout->addWidget(cancel_btn);

    // 将所有组件添加到主布局
    forgot_widget_layout->addWidget(new_password_widget);
    forgot_widget_layout->addWidget(confirm_password_widget);
    forgot_widget_layout->addWidget(email_widget);
    forgot_widget_layout->addWidget(verification_code_widget);
    forgot_widget_layout->addStretch(); // 添加弹性空间
    forgot_widget_layout->addWidget(button_widget);



    // 连接信号和槽
    connect(confirm_btn, &QPushButton::clicked, this, &ForgotPasswordWindow::onConfirmClicked);
    connect(cancel_btn, &QPushButton::clicked, this, &ForgotPasswordWindow::onCancelClicked);


}



void ForgotPasswordWindow::onConfirmClicked()
{
    if(false) {
        // 验证通过
        emit SignalBus::instance().toLogin();
    }
    else {
        // 验证失败提示
    };
}

void ForgotPasswordWindow::onCancelClicked()
{
    emit SignalBus::instance().toLogin();
}
