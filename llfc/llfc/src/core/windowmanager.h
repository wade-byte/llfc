#ifndef WINDOWMANAGER_H
#define WINDOWMANAGER_H

#include <QObject>
#include <QStateMachine>
#include <QPointer>
#include "windowstate.h"

class QMainWindow;

class WindowManager : public QObject {
    Q_OBJECT
public:
    explicit WindowManager(QObject* parent = nullptr);
    void start();

private:
    QStateMachine machine;
    QMap<WindowState, QState*> states;
    QPointer<QMainWindow> currentWindow;

    void setupStates();
    void connectSignals();
    void showWindow(WindowState state);
};

#endif // WINDOWMANAGER_H
