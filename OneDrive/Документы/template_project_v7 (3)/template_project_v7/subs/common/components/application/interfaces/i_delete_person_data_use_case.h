#ifndef I_DELETE_PERSON_DATA_USE_CASE_H
#define I_DELETE_PERSON_DATA_USE_CASE_H

#include <string>

namespace application::interfaces {

/*!
 * \brief Input of the delete use case: which record to delete.
 */
struct DeletePersonDataParams
{
    std::string location;
};

/*!
 * \brief Output of the delete use case.
 */
struct DeletePersonDataResult
{
    bool success = false;
    std::string error;
};

/*!
 * \brief Input port (contract): delete a person record.
 */
class IDeletePersonDataUseCase
{
public:
    virtual ~IDeletePersonDataUseCase() = default;

    virtual DeletePersonDataResult execute(const DeletePersonDataParams &params) = 0;
};

} // namespace application::interfaces

#endif // I_DELETE_PERSON_DATA_USE_CASE_H
