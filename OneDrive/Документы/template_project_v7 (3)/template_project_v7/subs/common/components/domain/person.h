#ifndef PERSON_H
#define PERSON_H

#include <string>

namespace domain {

/*!
 * \brief Person entity: last name, first name, middle name (optional) and email.
 *
 * The domain layer does not depend on Qt or on any storage format.
 */
struct Person
{
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string email;
};

/*!
 * \brief Checks the business rules for a person.
 * \return Empty string if the person is valid, otherwise the reason.
 */
std::string validatePerson(const Person &person);

/*!
 * \brief Minimal email check: one '@', non-empty local part,
 *        a dot inside the domain part, no spaces.
 */
bool isValidEmail(const std::string &email);

} // namespace domain

#endif // PERSON_H
