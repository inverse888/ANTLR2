#include "base_bootstrap.h"

#include <QApplication>

#include "base_composition.h"
#include "themes.h"

BaseBootstrap::BaseBootstrap(QApplication &app,
                             const QString &subprojectName,
                             const QString &displayName,
                             const QString &organization)
    : m_app(app)
    , m_subprojectName(subprojectName)
    , m_displayName(displayName)
    , m_organization(organization)
{
}

BaseBootstrap *BaseBootstrap::init()
{
    if (m_initialized) {
        return this;
    }
    m_initialized = true;

    // The names must be set before the composition asks for the data folder.
    QCoreApplication::setOrganizationName(m_organization);
    QCoreApplication::setApplicationName(m_subprojectName);

    presentation::themes::apply(m_app, m_subprojectName);

    return this;
}

int BaseBootstrap::run()
{
    init();

    BaseComposition composition(m_displayName, defaultPersonFilePath());
    composition.init()->show();

    return m_app.exec();
}
