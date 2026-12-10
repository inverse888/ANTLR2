#ifndef UPDATE_PERSON_DATA_USE_CASE_H
#define UPDATE_PERSON_DATA_USE_CASE_H

#include "i_person_storage_port.h"
#include "i_update_person_data_use_case.h"

namespace application::usecases {

/*!
 * \brief Replaces an existing person record with new validated values.
 *        Fails if there is nothing to update at the given location.
 */
class UpdatePersonDataUseCase : public interfaces::IUpdatePersonDataUseCase
{
public:
    explicit UpdatePersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::UpdatePersonDataResult
    execute(const interfaces::UpdatePersonDataParams &params) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // UPDATE_PERSON_DATA_USE_CASE_H
