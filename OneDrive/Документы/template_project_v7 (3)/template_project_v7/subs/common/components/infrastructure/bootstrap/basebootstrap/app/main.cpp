#include <QApplication>

#include "base_bootstrap.h"
#include "subproject_config.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    BaseBootstrap bootstrap(app,
                            QString::fromUtf8(SUBPROJECT_NAME),
                            QString::fromUtf8(SUBPROJECT_DISPLAY_NAME));
    return bootstrap.init()->run();
}
