#ifndef READ_PERSON_DATA_USE_CASE_H
#define READ_PERSON_DATA_USE_CASE_H

#include "i_person_storage_port.h"
#include "i_read_person_data_use_case.h"

namespace application::usecases {

/*!
 * \brief Loads last name, first name, middle name and email through the
 *        port and checks that the loaded data satisfies the domain rules.
 */
class ReadPersonDataUseCase : public interfaces::IReadPersonDataUseCase
{
public:
    explicit ReadPersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::ReadPersonDataResult execute(const interfaces::ReadPersonDataParams &params) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // READ_PERSON_DATA_USE_CASE_H
