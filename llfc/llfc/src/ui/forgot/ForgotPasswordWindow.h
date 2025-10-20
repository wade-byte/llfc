#ifndef FORGOTPASSWORDWINDOW_H
#define FORGOTPASSWORDWINDOW_H


#include <QMainWindow>

class QWidget;
class QVBoxLayout;
class QHBoxLayout;
class QLabel;
class QLineEdit;
class QPushButton;

class ForgotPasswordWindow : public QMainWindow {
    Q_OBJECT
public:
    ForgotPasswordWindow(QWidget* parent = nullptr);
    ~ForgotPasswordWindow();

private:
    void setupUI();

private slots:
    void onConfirmClicked();
    void onCancelClicked();


private:
    // 主窗口
    QWidget* forgot_widget = nullptr;
    QVBoxLayout* forgot_widget_layout = nullptr;

    // 新密码区域
    QWidget* new_password_widget = nullptr;
    QHBoxLayout* new_password_widget_layout = nullptr;
    QLabel* new_password_label = nullptr;
    QLineEdit* new_password_edit = nullptr;

    // 确认密码区域
    QWidget* confirm_password_widget = nullptr;
    QHBoxLayout* confirm_password_widget_layout = nullptr;
    QLabel* confirm_password_label = nullptr;
    QLineEdit* confirm_password_edit = nullptr;
    static const QRegularExpression PASSWORD_REGEX;

    // 邮箱区域
    QWidget* email_widget = nullptr;
    QHBoxLayout* email_widget_layout = nullptr;
    QLineEdit* email_edit = nullptr;
    QLabel* email_label = nullptr;

    // 验证码部分
    QWidget* verification_code_widget = nullptr;
    QHBoxLayout* verification_code_widget_layout = nullptr;
    QLineEdit* verification_code_edit = nullptr;
    QLabel* verification_code_label = nullptr;
    QPushButton* get_verification_code_ptn = nullptr;

    // 验证码验证相关
    QTimer* countdown_timer = nullptr;
    int countdown_seconds = 60;
    static QRegularExpression emailRegex;

    // 按钮区域
    QWidget* button_widget = nullptr;
    QHBoxLayout* button_widget_layout = nullptr;
    QPushButton* confirm_btn = nullptr;
    QPushButton* cancel_btn = nullptr;
};








#endif // FORGOTPASSWORDWINDOW_H
