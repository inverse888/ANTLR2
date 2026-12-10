#ifndef CREATE_PERSON_DTO_H
#define CREATE_PERSON_DTO_H

#include <string>

namespace application::dto {

/*!
 * \brief Person data passed between the application layer and adapters.
 */
struct CreatePersonDTO
{
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string email;
};

} // namespace application::dto

#endif // CREATE_PERSON_DTO_H
