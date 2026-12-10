#include "read_person_data_use_case.h"

#include "person.h"
#include "person_input.h"

namespace application::usecases {

ReadPersonDataUseCase::ReadPersonDataUseCase(ports::IPersonStoragePort &storage)
    : m_storage(storage)
{
}

interfaces::ReadPersonDataResult
ReadPersonDataUseCase::execute(const interfaces::ReadPersonDataParams &params)
{
    interfaces::ReadPersonDataResult result;

    const std::string source = trimmed(params.source);
    if (source.empty()) {
        result.error = "source is empty";
        return result;
    }

    const auto loaded = m_storage.load(source, result.error);
    if (!loaded)
        return result;

    const domain::Person person{loaded->lastName, loaded->firstName, loaded->middleName,
                                loaded->email};
    result.error = domain::validatePerson(person);
    if (!result.error.empty())
        return result;

    result.success = true;
    result.person = *loaded;
    return result;
}

} // namespace application::usecases
