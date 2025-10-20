#ifndef REGISTERWINDOW_H
#define REGISTERWINDOW_H

#include <QMainWindow>

class QLabel;
class QLineEdit;
class QPushButton;
class QVBoxLayout;
class QHBoxLayout;
class QTimer;
class UsernameValidator;
class QGridLayout;


class SideStackWidget : public QWidget {
    Q_OBJECT
public:
    SideStackWidget(const QString& label_name,
                    int label_width,
                    int label_height,
                    const QString& label_style,
                    const QString& edit_text,
                    int edit_width,
                    int edit_height,
                    const QString& edit_style,
                    const QString& show_label_style,
                    QWidget* parent = nullptr);

    QLineEdit* getEdit() {return input_edit;};
    QLabel* getLabel() {return input_label;};
    QLabel* getShowLabel() {return show_label;};

private:
    // 整体上是一个
    QLabel* input_label = nullptr;
    QLineEdit* input_edit = nullptr;
    QLabel* show_label = nullptr;
};


class VerificationCodeWidget : public QWidget {
    Q_OBJECT
public:
    VerificationCodeWidget(const QString& label_name,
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
                    QWidget* parent = nullptr);

    QLineEdit* getEdit() {return input_edit;};
    QLabel* getLabel() {return input_label;};
    QPushButton* getPushButton() {return get_verification_code_btn;};

private:
    QLabel* input_label = nullptr;
    QLineEdit* input_edit = nullptr;
    QPushButton* get_verification_code_btn = nullptr;
};







class RegisterWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit RegisterWindow(QWidget *parent = nullptr);

signals:
    void switchToLogin();
    void registerSuccess(const QString &username);

private slots:
    void onRegisterClicked();
    void onCancelClicked();
    void onGetVerificationCodeClicked();
    void updateVerificationCountdown();

private:
    void setupUI();
    void initializeValidator();
    void initializeConnections();
    bool validateInput();
    void startVerificationCountdown();
    void resetVerificationButton();


private:
    // 主窗口
    QWidget* register_widget = nullptr;
    QVBoxLayout* register_widget_layout = nullptr;



    // 用户名区域
    SideStackWidget* username_widget = nullptr;
    // 邮箱区域
    SideStackWidget* email_widget = nullptr;
    // 密码区域
    SideStackWidget* password_widget = nullptr;
    // 确认密码区域
    SideStackWidget* confirm_password_widget = nullptr;
    // 验证码区域
    VerificationCodeWidget* verification_code_widget = nullptr;

    // 验证码相关
    QTimer* countdown_timer = nullptr;
    int countdown_seconds = 60;
    static QRegularExpression emailRegex;


    // 按钮区域
    QWidget* button_widget = nullptr;
    QHBoxLayout* button_widget_layout = nullptr;
    // 注册按钮
    QPushButton *register_btn;
    // 取消按钮
    QPushButton *cancel_btn;



    // 验证器
    UsernameValidator* username_validator = nullptr;
};

#endif // REGISTERWINDOW_H
