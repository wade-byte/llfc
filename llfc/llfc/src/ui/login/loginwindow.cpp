#include "loginwindow.h"
#include "signalbus.h"
#include <QMessageBox>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

LoginWindow::LoginWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
    setWindowTitle("用户登录");
    setMinimumSize(400, 500); // 设置最小尺寸，允许窗口缩放
};

LoginWindow::~LoginWindow()
{

}

void LoginWindow::setupUI()
{
    // 创建中心窗口
    login_widget = new QWidget(this);
    setCentralWidget(login_widget);

    // 主垂直布局
    login_widget_layout = new QVBoxLayout(login_widget);
    login_widget_layout->setSpacing(0);
    login_widget_layout->setContentsMargins(0, 0, 0, 20);

    // ==================== 上半部分：图片区域 ====================
    image_widget = new QWidget();
    image_widget->setFixedHeight(200); // 设置固定高度
    image_widget->setStyleSheet("background-color: #f0f0f0; border-bottom: 1px solid #ddd;");
    image_widget_layout = new QVBoxLayout(image_widget);

    // 图片标签路径 =
        // 前缀 + .qrc提供资源的相对路径 =
        // / + /images/yasuo.jpg = ":/images/yasuo.jpg"

    QString path = ":/images/yasuo.jpg";
    if (original_pixmap.load(path) == false) {
        qDebug() << "fail to open file" << path;
    };
    image_label = new QLabel();
    image_label->setFixedSize(150, 150);
    image_label->setStyleSheet(
        "background-color: #e0e0e0;"
        "border: 2px dashed #999;"
        "border-radius: 10px;"
        "color: #666;"
        "font-size: 14px;"
        );
    image_label->setAlignment(Qt::AlignCenter);
    image_widget_layout->addWidget(image_label, 0, Qt::AlignCenter);
    image_widget_layout->setContentsMargins(0, 0, 0, 0);

    // ==================== 下半部分：登录表单区域 ====================
    user_widget = new QWidget();
    user_widget->setStyleSheet("background-color: white;");
    user_widget_layout = new QVBoxLayout(user_widget);
    user_widget_layout->setSpacing(20);
    user_widget_layout->setContentsMargins(40, 30, 40, 20);

    // 用户名区域 - 水平布局
    username_widget = new QWidget();
    username_widget_layout = new QHBoxLayout(username_widget);
    username_widget_layout->setContentsMargins(0, 0, 0, 0);
    username_label = new QLabel("用户名:");
    username_label->setFixedWidth(80);
    username_label->setStyleSheet("font-size: 14px; color: #333;");
    username_edit = new QLineEdit();
    username_edit->setPlaceholderText("请输入用户名");
    username_edit->setStyleSheet(
        "QLineEdit {"
        "    border: 1px solid #ccc;"
        "    border-radius: 4px;"
        "    padding: 8px;"
        "    font-size: 14px;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #4CAF50;"
        "}"
        );

    username_widget_layout->addWidget(username_label);
    username_widget_layout->addWidget(username_edit);
    // 密码区域 - 水平布局
    password_widget = new QWidget();
    password_widget_layout = new QHBoxLayout(password_widget);
    password_widget_layout->setContentsMargins(0, 0, 0, 0);
    password_label = new QLabel("密码:");
    password_label->setFixedWidth(80);
    password_label->setStyleSheet("font-size: 14px; color: #333;");
    password_edit = new QLineEdit();
    password_edit->setPlaceholderText("请输入密码");
    password_edit->setEchoMode(QLineEdit::Password);
    password_edit->setStyleSheet(
        "QLineEdit {"
        "    border: 1px solid #ccc;"
        "    border-radius: 4px;"
        "    padding: 8px;"
        "    font-size: 14px;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #4CAF50;"
        "}"
        );

    password_widget_layout->addWidget(password_label);
    password_widget_layout->addWidget(password_edit);

    // 忘记密码按钮 - 靠右对齐
    forgot_btn_widget = new QWidget();
    forgot_btn_widget_layout = new QHBoxLayout(forgot_btn_widget);
    forgot_btn_widget_layout->setContentsMargins(0, 0, 0, 0);
    forgot_password_btn = new QPushButton("忘记密码?");
    forgot_password_btn->setStyleSheet(
        "QPushButton {"
        "    color: #666;"
        "    border: none;"
        "    background: transparent;"
        "    font-size: 12px;"
        "    text-decoration: underline;"
        "}"
        "QPushButton:hover {"
        "    color: #4CAF50;"
        "}"
        );

    forgot_btn_widget_layout->addStretch(); // 添加弹性空间
    forgot_btn_widget_layout->addWidget(forgot_password_btn);

    // 登录按钮
    login_btn = new QPushButton("登录");
    login_btn->setStyleSheet(
        "QPushButton {"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 10px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #3d8b40;"
        "}"
        );

    // 注册按钮
    register_btn = new QPushButton("注册");
    register_btn->setStyleSheet(
        "QPushButton {"
        "    background-color: #2196F3;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 10px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #1e88e5;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #1976d2;"
        "}"
        );

    // 将组件添加到下半部分布局
    user_widget_layout->addWidget(username_widget);
    user_widget_layout->addWidget(password_widget);
    user_widget_layout->addWidget(forgot_btn_widget);
    user_widget_layout->addWidget(login_btn);
    user_widget_layout->addWidget(register_btn);

    // 将上下两部分添加到主布局
    login_widget_layout->addWidget(image_widget);
    login_widget_layout->addWidget(user_widget);

    // 连接信号和槽
    connect(login_btn, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(register_btn, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
    connect(forgot_password_btn, &QPushButton::clicked, this, &LoginWindow::onForgotPasswordClicked);
}

void LoginWindow::init() {

};











void LoginWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    // 窗口大小改变时，重新缩放图片
    if (!original_pixmap.isNull() && image_widget && image_label) {
        QPixmap scaledPixmap = original_pixmap.scaled(
            image_widget->width(), image_widget->height(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            );
        image_label->setPixmap(scaledPixmap);
    }
}


void LoginWindow::onLoginClicked()
{
    if( false) {
        /*验证通过*/
        emit SignalBus::instance().toMain();
    }
    else {
        // 登录失败提示
    };

}

void LoginWindow::onRegisterClicked()
{
    emit SignalBus::instance().toRegister();
}

void LoginWindow::onForgotPasswordClicked()
{
    emit SignalBus::instance().toForgotPassword();
}
