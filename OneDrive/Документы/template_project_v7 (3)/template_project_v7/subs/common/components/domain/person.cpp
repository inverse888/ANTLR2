#include "person.h"

namespace domain {

bool isValidEmail(const std::string &email)
{
    if (email.find(' ') != std::string::npos)
        return false;

    const auto at = email.find('@');
    if (at == std::string::npos || at == 0 || email.find('@', at + 1) != std::string::npos)
        return false;

    const std::string domainPart = email.substr(at + 1);
    const auto dot = domainPart.find('.');
    return dot != std::string::npos && dot != 0 && dot != domainPart.size() - 1;
}

std::string validatePerson(const Person &person)
{
    if (person.lastName.empty())
        return "last name is empty";
    if (person.firstName.empty())
        return "first name is empty";
    if (person.email.empty())
        return "email is empty";
    if (!isValidEmail(person.email))
        return "email is invalid: " + person.email;
    return {};
}

} // namespace domain
