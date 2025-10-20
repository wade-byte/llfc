#include <QApplication>
#include "windowmanager.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    WindowManager wm;
    wm.start();
    return app.exec();
}
