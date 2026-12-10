#ifndef DELETE_PERSON_DATA_USE_CASE_H
#define DELETE_PERSON_DATA_USE_CASE_H

#include "i_delete_person_data_use_case.h"
#include "i_person_storage_port.h"

namespace application::usecases {

/*!
 * \brief Deletes a person record. Fails if there is nothing to delete.
 */
class DeletePersonDataUseCase : public interfaces::IDeletePersonDataUseCase
{
public:
    explicit DeletePersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::DeletePersonDataResult
    execute(const interfaces::DeletePersonDataParams &params) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // DELETE_PERSON_DATA_USE_CASE_H
