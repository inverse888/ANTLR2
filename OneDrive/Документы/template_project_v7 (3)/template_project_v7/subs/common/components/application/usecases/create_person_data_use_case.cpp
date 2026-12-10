#include "create_person_data_use_case.h"

#include "person_input.h"

namespace application::usecases {

CreatePersonDataUseCase::CreatePersonDataUseCase(ports::IPersonStoragePort &storage)
    : m_storage(storage)
{
}

interfaces::CreatePersonDataResult
CreatePersonDataUseCase::execute(const interfaces::CreatePersonDataParams &params,
                                 const interfaces::CreatePersonDataOptions &options)
{
    interfaces::CreatePersonDataResult result;

    dto::CreatePersonDTO person;
    result.error = toValidatedPerson(params.lastName, params.firstName, params.middleName,
                                     params.email, person);
    if (!result.error.empty())
        return result;

    const std::string destination = trimmed(params.destination);
    if (destination.empty()) {
        result.error = "destination is empty";
        return result;
    }
    if (!options.overwriteExisting && m_storage.exists(destination)) {
        result.error = "destination already exists: " + destination;
        return result;
    }

    if (!m_storage.save(person, destination, result.error))
        return result;

    result.success = true;
    result.person = person;
    return result;
}

} // namespace application::usecases
