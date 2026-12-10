#ifndef I_CREATE_PERSON_DATA_USE_CASE_H
#define I_CREATE_PERSON_DATA_USE_CASE_H

#include <string>

#include "create_person_dto.h"

namespace application::interfaces {

/*!
 * \brief Input of the create use case: what to save and where.
 */
struct CreatePersonDataParams
{
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string email;
    std::string destination;
};

/*!
 * \brief Optional settings of the create use case.
 */
struct CreatePersonDataOptions
{
    /*! If false, an existing destination is not overwritten. */
    bool overwriteExisting = true;
};

/*!
 * \brief Output of the create use case.
 */
struct CreatePersonDataResult
{
    bool success = false;
    std::string error;
    dto::CreatePersonDTO person;
};

/*!
 * \brief Input port (contract): create a person record.
 *
 * Driving adapters (controllers) depend on this interface,
 * not on the concrete use case class.
 */
class ICreatePersonDataUseCase
{
public:
    virtual ~ICreatePersonDataUseCase() = default;

    virtual CreatePersonDataResult execute(const CreatePersonDataParams &params,
                                           const CreatePersonDataOptions &options = {}) = 0;
};

} // namespace application::interfaces

#endif // I_CREATE_PERSON_DATA_USE_CASE_H
