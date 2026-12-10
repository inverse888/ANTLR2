#ifndef BASE_BOOTSTRAP_H
#define BASE_BOOTSTRAP_H

#include <QString>

class QApplication;

/*!
 * \brief Application start-up: everything that has to happen between
 *        creating QApplication and entering the event loop.
 *
 * Sets the organization and application names (the data folder depends on
 * them), applies the theme of the subproject, builds BaseComposition,
 * shows its window and runs the event loop. main() only creates
 * QApplication and calls run().
 */
class BaseBootstrap
{
public:
    /*!
     * \param app           the application object created in main()
     * \param subprojectName  short name ("sender", "receiver"), also selects the theme
     * \param displayName     title of the main window
     * \param organization    organization name for QStandardPaths
     */
    BaseBootstrap(QApplication &app,
                  const QString &subprojectName,
                  const QString &displayName,
                  const QString &organization = QStringLiteral("QtProject"));

    /*!
     * \brief Sets the organization and application names and applies the theme.
     *        Call once after construction (run() calls it when it was not called).
     * \return this bootstrap
     */
    BaseBootstrap *init();

    /*!
     * \brief Shows the window and runs the event loop.
     * \return the exit code of QApplication::exec()
     */
    int run();

private:
    QApplication &m_app;
    QString m_subprojectName;
    QString m_displayName;
    QString m_organization;
    bool m_initialized = false;
};

#endif // BASE_BOOTSTRAP_H
