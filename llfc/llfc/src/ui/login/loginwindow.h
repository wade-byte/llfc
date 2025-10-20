#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>

class QWidget;
class QHBoxLayout;
class QVBoxLayout;
class QLabel;
class QLineEdit;
class QPushButton;

class LoginWindow : public QMainWindow {
    Q_OBJECT
public:
    LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

private:
    void setupUI();
    void init();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onForgotPasswordClicked();

private:
    // 主窗口
    QWidget* login_widget = nullptr;            // 主窗口
    QVBoxLayout* login_widget_layout = nullptr; // 主窗口布局

    // 上半部图片区域
    QWidget* image_widget = nullptr;            // 图片窗口
    QVBoxLayout* image_widget_layout = nullptr; // 图片窗口布局
    QLabel* image_label = nullptr;              // 图片显示区
    QPixmap original_pixmap;                    // 保存原始图片

    // 下半区界面区域
    QWidget *user_widget = nullptr;             // 用户窗口
    QVBoxLayout* user_widget_layout = nullptr;  // 用户窗口布局

    QWidget* username_widget = nullptr;             // 用户名窗口
    QHBoxLayout* username_widget_layout = nullptr;  // 用户名窗口布局
    QLabel *username_label = nullptr;
    QLineEdit *username_edit = nullptr;

    QWidget* password_widget;               // 密码窗口
    QHBoxLayout* password_widget_layout;    // 密码窗口布局
    QLabel *password_label;
    QLineEdit *password_edit;

    QWidget* forgot_btn_widget = nullptr;               // 忘记密码窗口
    QHBoxLayout* forgot_btn_widget_layout = nullptr;    // 忘记密码窗口布局
    QPushButton *forgot_password_btn = nullptr;         // 忘记密码按钮


    QPushButton *login_btn = nullptr;       // 登录按钮
    QPushButton *register_btn = nullptr;    // 注册按钮





};










#endif // LOGINWINDOW_H
