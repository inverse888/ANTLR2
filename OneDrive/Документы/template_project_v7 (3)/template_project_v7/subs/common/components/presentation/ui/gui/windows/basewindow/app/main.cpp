#include <QApplication>

#include "base_window.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    BaseWindow window;
    window.init();
    window.show();

    return app.exec();
}
