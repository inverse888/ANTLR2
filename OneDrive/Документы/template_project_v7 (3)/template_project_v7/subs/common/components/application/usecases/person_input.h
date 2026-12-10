#ifndef PERSON_INPUT_H
#define PERSON_INPUT_H

#include <string>

#include "create_person_dto.h"

namespace application::usecases {

/*!
 * \brief Removes leading and trailing whitespace.
 */
std::string trimmed(const std::string &value);

/*!
 * \brief Trims the typed values, checks them by the domain rules and
 *        fills \a person. Returns an empty string or the reason of failure.
 */
std::string toValidatedPerson(const std::string &lastName, const std::string &firstName,
                              const std::string &middleName, const std::string &email,
                              dto::CreatePersonDTO &person);

} // namespace application::usecases

#endif // PERSON_INPUT_H
