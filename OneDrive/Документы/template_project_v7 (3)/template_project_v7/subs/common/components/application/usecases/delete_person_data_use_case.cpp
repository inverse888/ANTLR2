#include "delete_person_data_use_case.h"

#include "person_input.h"

namespace application::usecases {

DeletePersonDataUseCase::DeletePersonDataUseCase(ports::IPersonStoragePort &storage)
    : m_storage(storage)
{
}

interfaces::DeletePersonDataResult
DeletePersonDataUseCase::execute(const interfaces::DeletePersonDataParams &params)
{
    interfaces::DeletePersonDataResult result;

    const std::string location = trimmed(params.location);
    if (location.empty()) {
        result.error = "location is empty";
        return result;
    }
    if (!m_storage.exists(location)) {
        result.error = "nothing to delete: " + location;
        return result;
    }

    result.success = m_storage.remove(location, result.error);
    return result;
}

} // namespace application::usecases
