#include "update_person_data_use_case.h"

#include "person_input.h"

namespace application::usecases {

UpdatePersonDataUseCase::UpdatePersonDataUseCase(ports::IPersonStoragePort &storage)
    : m_storage(storage)
{
}

interfaces::UpdatePersonDataResult
UpdatePersonDataUseCase::execute(const interfaces::UpdatePersonDataParams &params)
{
    interfaces::UpdatePersonDataResult result;

    const std::string location = trimmed(params.location);
    if (location.empty()) {
        result.error = "location is empty";
        return result;
    }
    if (!m_storage.exists(location)) {
        result.error = "nothing to update: " + location;
        return result;
    }

    dto::CreatePersonDTO person;
    result.error = toValidatedPerson(params.lastName, params.firstName, params.middleName,
                                     params.email, person);
    if (!result.error.empty())
        return result;

    if (!m_storage.save(person, location, result.error))
        return result;

    result.success = true;
    result.person = person;
    return result;
}

} // namespace application::usecases
