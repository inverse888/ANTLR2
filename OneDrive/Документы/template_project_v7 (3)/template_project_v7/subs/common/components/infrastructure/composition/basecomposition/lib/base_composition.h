#ifndef BASE_COMPOSITION_H
#define BASE_COMPOSITION_H

#include <QString>

#include "base_coordinator.h"
#include "base_window.h"
#include "create_person_data_use_case.h"
#include "delete_person_data_use_case.h"
#include "io_file_adapter.h"
#include "person_controller.h"
#include "read_person_data_use_case.h"
#include "update_person_data_use_case.h"

/*!
 * \brief Composition root: the only place that knows every concrete class.
 *
 * Creates the JSON adapter, the four CRUD use cases, the controller, the
 * window and the coordinator, and wires them together. Swapping the storage (e.g. a
 * database instead of JSON) means changing only this class.
 */
class BaseComposition
{
public:
    BaseComposition(const QString &title, const QString &defaultFilePath);

    /*!
     * \brief Initializes the window and the coordinator and sets the title and the
     *        default file. Call once after construction.
     * \return this composition
     */
    BaseComposition *init();

    BaseWindow &window();
    void show();

private:
    adapters::storage::IOFileAdapter m_storage;
    application::usecases::CreatePersonDataUseCase m_createUseCase;
    application::usecases::ReadPersonDataUseCase m_readUseCase;
    application::usecases::UpdatePersonDataUseCase m_updateUseCase;
    application::usecases::DeletePersonDataUseCase m_deleteUseCase;
    adapters::controllers::PersonController m_controller;
    BaseWindow m_window;
    BaseCoordinator m_coordinator;
    QString m_title;
    QString m_defaultFilePath;
    bool m_initialized = false;
};

/*!
 * \brief Default file: `QStandardPaths::AppDataLocation` + `/person.json`,
 *        e.g. `%APPDATA%/QtProject/<application>/person.json` on Windows.
 */
QString defaultPersonFilePath();

#endif // BASE_COMPOSITION_H
