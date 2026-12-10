#ifndef I_UPDATE_PERSON_DATA_USE_CASE_H
#define I_UPDATE_PERSON_DATA_USE_CASE_H

#include <string>

#include "create_person_dto.h"

namespace application::interfaces {

/*!
 * \brief Input of the update use case: new values and the existing record.
 */
struct UpdatePersonDataParams
{
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string email;
    std::string location;
};

/*!
 * \brief Output of the update use case.
 */
struct UpdatePersonDataResult
{
    bool success = false;
    std::string error;
    dto::CreatePersonDTO person;
};

/*!
 * \brief Input port (contract): update an existing person record.
 */
class IUpdatePersonDataUseCase
{
public:
    virtual ~IUpdatePersonDataUseCase() = default;

    virtual UpdatePersonDataResult execute(const UpdatePersonDataParams &params) = 0;
};

} // namespace application::interfaces

#endif // I_UPDATE_PERSON_DATA_USE_CASE_H
