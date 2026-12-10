#include "person_input.h"

#include "person.h"

namespace application::usecases {

std::string trimmed(const std::string &value)
{
    const char *spaces = " \t\r\n";
    const auto begin = value.find_first_not_of(spaces);
    if (begin == std::string::npos)
        return {};
    const auto end = value.find_last_not_of(spaces);
    return value.substr(begin, end - begin + 1);
}

std::string toValidatedPerson(const std::string &lastName, const std::string &firstName,
                              const std::string &middleName, const std::string &email,
                              dto::CreatePersonDTO &person)
{
    const domain::Person entity{trimmed(lastName), trimmed(firstName), trimmed(middleName),
                                trimmed(email)};

    const std::string error = domain::validatePerson(entity);
    if (!error.empty())
        return error;

    person = {entity.lastName, entity.firstName, entity.middleName, entity.email};
    return {};
}

} // namespace application::usecases
