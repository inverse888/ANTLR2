#ifndef BASE_COORDINATOR_H
#define BASE_COORDINATOR_H

#include <QObject>

class BaseWindow;

namespace adapters::controllers {
class PersonController;
}

/*!
 * \brief Connects BaseWindow with PersonController:
 *        button signal -> controller (use case) -> result shown in the window.
 */
class BaseCoordinator : public QObject
{
    Q_OBJECT
public:
    BaseCoordinator(BaseWindow &window, adapters::controllers::PersonController &controller,
                    QObject *parent = nullptr);

    /*!
     * \brief Makes the connections. Call once after construction.
     * \return this coordinator
     */
    BaseCoordinator *init();

private:
    BaseWindow &m_window;
    adapters::controllers::PersonController &m_controller;
    bool m_initialized = false;
};

#endif // BASE_COORDINATOR_H
