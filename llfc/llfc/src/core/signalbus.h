#ifndef SIGNALBUS_H
#define SIGNALBUS_H

#include <QObject>

class SignalBus : public QObject {
    Q_OBJECT
public:
    static SignalBus& instance() {
        static SignalBus bus;
        return bus;
    }

signals:
    // 界面跳转相关
    void toRegister();
    void toForgotPassword();
    void toLogin();
    void toMain();

    // 登录业务相关
    void loginSuccess();
    void logoutRequested();

private:
    explicit SignalBus(QObject* parent = nullptr) : QObject(parent) {}
};

#endif
