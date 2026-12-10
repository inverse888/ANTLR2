#ifndef CREATE_PERSON_DATA_USE_CASE_H
#define CREATE_PERSON_DATA_USE_CASE_H

#include "i_create_person_data_use_case.h"
#include "i_person_storage_port.h"

namespace application::usecases {

/*!
 * \brief Takes last name, first name, middle name and email,
 *        validates them by the domain rules and saves them through the port.
 */
class CreatePersonDataUseCase : public interfaces::ICreatePersonDataUseCase
{
public:
    explicit CreatePersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::CreatePersonDataResult
    execute(const interfaces::CreatePersonDataParams &params,
            const interfaces::CreatePersonDataOptions &options = {}) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // CREATE_PERSON_DATA_USE_CASE_H
