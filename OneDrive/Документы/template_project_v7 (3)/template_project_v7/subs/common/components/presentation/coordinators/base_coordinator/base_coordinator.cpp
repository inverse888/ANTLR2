#include "base_coordinator.h"

#include "base_window.h"
#include "person_controller.h"

using adapters::controllers::PersonController;

BaseCoordinator::BaseCoordinator(BaseWindow &window, PersonController &controller,
                                 QObject *parent)
    : QObject(parent)
    , m_window(window)
    , m_controller(controller)
{
}

BaseCoordinator *BaseCoordinator::init()
{
    if (m_initialized) {
        return this;
    }
    m_initialized = true;

    connect(&m_window, &BaseWindow::saveRequested, &m_controller, &PersonController::createPerson);
    connect(&m_window, &BaseWindow::loadRequested, &m_controller, &PersonController::readPerson);
    connect(&m_window, &BaseWindow::updateRequested, &m_controller, &PersonController::updatePerson);
    connect(&m_window, &BaseWindow::deleteRequested, &m_controller, &PersonController::deletePerson);

    connect(&m_controller, &PersonController::personSaved, &m_window, &BaseWindow::showSaved);
    connect(&m_controller, &PersonController::personLoaded, &m_window, &BaseWindow::showPerson);
    connect(&m_controller, &PersonController::personUpdated, &m_window, &BaseWindow::showUpdated);
    connect(&m_controller, &PersonController::personDeleted, &m_window, &BaseWindow::showDeleted);
    connect(&m_controller, &PersonController::failed, &m_window, &BaseWindow::showError);

    return this;
}
