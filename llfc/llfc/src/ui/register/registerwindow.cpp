#include "RegisterWindow.h"
#include "validator.h"
#include "signalbus.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QTimer>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

SideStackWidget::SideStackWidget(const QString& label_name,
                                 int label_width,
                                 int label_height,
                                 const QString& label_style,
                                 const QString& edit_text,
                                 int edit_width,
                                 int edit_height,
                                 const QString& edit_style,
                                 const QString& show_label_style,
                                 QWidget* parent)
    : QWidget(parent)
{
    QGridLayout* grid_layout = new QGridLayout(this);
    grid_layout->setContentsMargins(0, 0, 0, 0);
    grid_layout->setHorizontalSpacing(0);
    grid_layout->setVerticalSpacing(0);

    // 创建控件
    input_label = new QLabel(label_name);
    input_label->setFixedSize(label_width, label_height);
    input_label->setStyleSheet(label_style);
    input_label->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);

    input_edit = new QLineEdit(edit_text);
    input_edit->setFixedSize(edit_width, edit_height);
    input_edit->setStyleSheet(edit_style);

    show_label = new QLabel("");
    show_label->setAlignment(Qt::AlignLeft);
    show_label->setStyleSheet(label_style);

    // 精确的网格位置和对齐
    // input_label: 第0行第0列，垂直居中+左对齐
    grid_layout->addWidget(input_label, 0, 0, 1, 1, Qt::AlignVCenter | Qt::AlignLeft);

    // input_edit: 第0行第1列，垂直居中+左对齐
    grid_layout->addWidget(input_edit, 0, 1, 1, 1, Qt::AlignVCenter | Qt::AlignLeft);

    // show_label: 第1行第1列，左对齐（与input_edit左边缘对齐）
    grid_layout->addWidget(show_label, 1, 1, 1, 1, Qt::AlignLeft);

    // 列设置
    grid_layout->setColumnMinimumWidth(0, label_width);
    grid_layout->setColumnStretch(0, 0);
    grid_layout->setColumnStretch(1, 1);
};



VerificationCodeWidget::VerificationCodeWidget(const QString& label_name,
                                       int label_width,
                                       int label_height,
                                       const QString& label_style,
                                       const QString& edit_text,
                                       int edit_width,
                                       int edit_height,
                                       const QString& edit_style,
                                       int btn_width,
                                       int btn_height,
                                       const QString& btn_style,
                                       QWidget* parent)
    : QWidget(parent)
{
    QGridLayout* grid_layout = new QGridLayout(this);
    grid_layout->setContentsMargins(0, 0, 0, 0);
    grid_layout->setHorizontalSpacing(0);
    grid_layout->setVerticalSpacing(0);

    // 创建控件
    input_label = new QLabel(label_name);
    input_label->setFixedSize(label_width, label_height);
    input_label->setStyleSheet(label_style);
    input_label->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    input_edit = new QLineEdit(edit_text);
    input_edit->setFixedSize(edit_width, edit_height);
    input_edit->setStyleSheet(edit_style);
    get_verification_code_btn = new QPushButton();
    get_verification_code_btn->setFixedSize(btn_width, btn_height);
    get_verification_code_btn->setStyleSheet(btn_style);

    QHBoxLayout* sub_layout = new QHBoxLayout();
    sub_layout->setContentsMargins(0, 0, 0, 0);
    sub_layout->setSpacing(20);
    sub_layout->addWidget(input_edit);
    sub_layout->addWidget(get_verification_code_btn);
    // 精确的网格位置和对齐
    // input_label: 第0行第0列，垂直居中+左对齐
    grid_layout->addWidget(input_label, 0, 0, 1, 1, Qt::AlignVCenter | Qt::AlignLeft);

    // input_edit: 第0行第1列，垂直居中+左对齐
    grid_layout->addLayout(sub_layout, 0, 1, 1, 1, Qt::AlignVCenter | Qt::AlignLeft);

    // 列设置
    grid_layout->setColumnMinimumWidth(0, label_width);
    grid_layout->setColumnStretch(0, 0);
    grid_layout->setColumnStretch(1, 1);
};

QRegularExpression RegisterWindow::emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");


RegisterWindow::RegisterWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
    initializeValidator();
    initializeConnections();
    setWindowTitle("用户注册");
    setMinimumSize(400, 500);
}

void RegisterWindow::setupUI()
{
    // 主窗口
    register_widget = new QWidget(this);
    setCentralWidget(register_widget);

    register_widget_layout = new QVBoxLayout(register_widget);
    register_widget_layout->setSpacing(20);
    register_widget_layout->setContentsMargins(30, 30, 30, 30);

    QString inputLabelStyle =
        "QLabel {"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    color: #4CAF50;"  // 清新的绿色
        "    background-color: transparent;"
        "    padding: 5px;"
        "    border-radius: 5px;"
        "    font-family: Arial, sans-serif;"
        "}";

    QString inputEditStyle =
        "QLineEdit {"
        "    font-size: 14px;"
        "    border: 1px solid #ced4da;"  // 边框为浅灰色，给人洁净感
        "    border-radius: 5px;"  // 圆角
        "    padding: 10px;"  // 内边距，使输入框看起来不那么拥挤
        "    background-color: #f8f9fa;"  // 浅色背景，增加清晰感
        "    font-family: Arial, sans-serif;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #4CAF50;"  // 焦点状态，边框变为绿色，突出清晰感
        "    background-color: #ffffff;"  // 背景变为白色
        "}";

    QString buttonStyle =
        "QPushButton {"
        "    font-size: 16px;"
        "    background-color: #4CAF50;"  // 绿色背景，符合清新感
        "    color: white;"  // 白色字体
        "    border: none;"  // 去掉默认的边框
        "    border-radius: 5px;"  // 圆角按钮
        "    padding: 10px 20px;"  // 添加内边距，增加按钮的点击区域
        "    font-family: Arial, sans-serif;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"  // 悬停时，按钮颜色变暗
        "}"
        "QPushButton:pressed {"
        "    background-color: #388e3c;"  // 按下时，按钮颜色变更
        "}"
        "QPushButton:disabled {"
        "    background-color: #cccccc;"  // 按钮不可用时，背景为灰色
        "    color: #666666;"  // 文字变灰
        "}";


    // 用户名区域
    username_widget =
        new SideStackWidget("用户名:",80,30,"","请输入用户名",250,30,"", "",this);
    // 邮箱区域
    email_widget = new SideStackWidget("邮箱:",80,30,"","请输入邮箱",250,30,"", "",this);
    // 密码区域
    password_widget = new SideStackWidget("密码:",80,30,"","请输入密码",250,30,"", "",this);
    // 确认密码
    confirm_password_widget = new SideStackWidget("确认密码:",80,30,"","请再次输入",250,30,"", "",this);
    // 验证码区域
    verification_code_widget = new VerificationCodeWidget("验证码:",80,30,"","请再次输入密码",
        250, 30, "", 80, 30, "", this);

    // 按钮区域
    button_widget = new QWidget();
    button_widget_layout = new QHBoxLayout(button_widget);
    button_widget_layout->setContentsMargins(0, 0, 0, 0);
    button_widget_layout->setSpacing(20);
    register_btn = new QPushButton("确定");
    cancel_btn = new QPushButton("取消");

    button_widget_layout->addWidget(register_btn);
    button_widget_layout->addWidget(cancel_btn);

    // 将所有组件添加到主布局
    register_widget_layout->addWidget(username_widget);
    register_widget_layout->addWidget(email_widget);
    register_widget_layout->addWidget(password_widget);
    register_widget_layout->addWidget(confirm_password_widget);
    register_widget_layout->addWidget(verification_code_widget);
    register_widget_layout->addStretch();
    register_widget_layout->addWidget(button_widget);

    // 初始化倒计时定时器
    countdown_timer = new QTimer(this);
    countdown_timer->setSingleShot(false);
}

void RegisterWindow::initializeValidator() {

    username_validator = new UsernameValidator(username_widget->getEdit(), username_widget->getShowLabel(), this);
};

void RegisterWindow::initializeConnections()
{
    connect(register_btn, &QPushButton::clicked, this, &RegisterWindow::onRegisterClicked);
    connect(cancel_btn, &QPushButton::clicked, this, &RegisterWindow::onCancelClicked);
    connect(verification_code_widget->getPushButton(), &QPushButton::clicked, this, &RegisterWindow::onGetVerificationCodeClicked);
    connect(countdown_timer, &QTimer::timeout, this, &RegisterWindow::updateVerificationCountdown);

    // 验证器
    connect(username_widget->getEdit(), &QLineEdit::textChanged, username_validator, &UsernameValidator::delayValidate);
}

bool RegisterWindow::validateInput()
{
    return true;
}

void RegisterWindow::onRegisterClicked()
{
    if (!validateInput()) {
        return;
    }

    QString username = username_widget->getEdit()->text().trimmed();

    // 模拟注册成功
    emit registerSuccess(username);
}

void RegisterWindow::onCancelClicked()
{
    emit SignalBus::instance().toLogin();
}

void RegisterWindow::onGetVerificationCodeClicked()
{
    auto email_edit = email_widget->getEdit();
    QString email = email_edit->text().trimmed();
    if (email.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入邮箱地址以获取验证码！");
        email_edit->setFocus();
        return;
    }
    if (!emailRegex.match(email).hasMatch()) {
        QMessageBox::warning(this, "输入错误", "请输入有效的邮箱地址！");
        email_edit->setFocus();
        return;
    }
    // 开始倒计时
    startVerificationCountdown();
    // 发送验证码

    if(false) {
        // 验证成功
        emit SignalBus::instance().toLogin();
    }
    else {
        // 提示验证失效
    };
}

void RegisterWindow::startVerificationCountdown()
{
    countdown_seconds = 60;
    verification_code_widget->getPushButton()->setEnabled(false);
    countdown_timer->start(1000);
    updateVerificationCountdown();
}

void RegisterWindow::updateVerificationCountdown()
{
    if (countdown_seconds > 0) {
        verification_code_widget->getPushButton()->setText(QString("%1秒后重新获取").arg(countdown_seconds));
        countdown_seconds--;
    } else {
        resetVerificationButton();
    }
}

void RegisterWindow::resetVerificationButton()
{
    countdown_timer->stop();
    verification_code_widget->getPushButton()->setEnabled(true);
    verification_code_widget->getPushButton()->setText("获取验证码");
}
