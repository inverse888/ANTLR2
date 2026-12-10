#ifndef I_READ_PERSON_DATA_USE_CASE_H
#define I_READ_PERSON_DATA_USE_CASE_H

#include <string>

#include "create_person_dto.h"

namespace application::interfaces {

/*!
 * \brief Input of the read use case: where to read the person from.
 */
struct ReadPersonDataParams
{
    std::string source;
};

/*!
 * \brief Output of the read use case.
 */
struct ReadPersonDataResult
{
    bool success = false;
    std::string error;
    dto::CreatePersonDTO person;
};

/*!
 * \brief Input port (contract): read a person record.
 */
class IReadPersonDataUseCase
{
public:
    virtual ~IReadPersonDataUseCase() = default;

    virtual ReadPersonDataResult execute(const ReadPersonDataParams &params) = 0;
};

} // namespace application::interfaces

#endif // I_READ_PERSON_DATA_USE_CASE_H
