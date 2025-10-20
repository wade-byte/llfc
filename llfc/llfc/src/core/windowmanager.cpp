
#include "windowmanager.h"
#include "loginwindow.h"
#include "registerwindow.h"
#include "forgotpasswordwindow.h"
#include "mainwindow.h"
#include "signalbus.h"
#include <QDebug>

WindowManager::WindowManager(QObject* parent)
    : QObject(parent) {
    setupStates();
    connectSignals();
}

void WindowManager::setupStates() {
    auto loginState = new QState();
    auto registerState = new QState();
    auto forgotState = new QState();
    auto mainState = new QState();

    states[WindowState::Login] = loginState;
    states[WindowState::Register] = registerState;
    states[WindowState::ForgotPassword] = forgotState;
    states[WindowState::Main] = mainState;

    // 状态进入时显示对应窗口
    for (auto element : states.toStdMap()) {
        auto type = element.first;
        auto state = element.second;
        connect(state, &QState::entered, this, [=]() {
            showWindow(type);
        });
    }

    // 状态转换规则
    loginState->addTransition(&SignalBus::instance(), &SignalBus::toRegister, registerState);
    loginState->addTransition(&SignalBus::instance(), &SignalBus::toForgotPassword, forgotState);
    registerState->addTransition(&SignalBus::instance(), &SignalBus::toLogin, loginState);
    forgotState->addTransition(&SignalBus::instance(), &SignalBus::toLogin, loginState);
    loginState->addTransition(&SignalBus::instance(), &SignalBus::loginSuccess, mainState);
    mainState->addTransition(&SignalBus::instance(), &SignalBus::logoutRequested, loginState);

    machine.addState(loginState);
    machine.addState(registerState);
    machine.addState(forgotState);
    machine.addState(mainState);
    machine.setInitialState(loginState);
}

void WindowManager::connectSignals() {
    connect(&machine, &QStateMachine::started, [=]() {
        qDebug() << "StateMachine started.";
    });
}

void WindowManager::start() {
    machine.start();
}

void WindowManager::showWindow(WindowState state) {
    if (currentWindow) {
        currentWindow->hide();
        currentWindow->deleteLater();
    }

    switch (state) {
    case WindowState::Login:
        currentWindow = new LoginWindow();
        break;
    case WindowState::Register:
        currentWindow = new RegisterWindow();
        break;
    case WindowState::ForgotPassword:
        currentWindow = new ForgotPasswordWindow();
        break;
    case WindowState::Main:
        currentWindow = new MainWindow();
        break;
    default:
        return;
    }

    currentWindow->show();
}
