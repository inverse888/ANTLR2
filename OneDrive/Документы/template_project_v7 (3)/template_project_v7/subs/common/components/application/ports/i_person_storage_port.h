#ifndef I_PERSON_STORAGE_PORT_H
#define I_PERSON_STORAGE_PORT_H

#include <optional>
#include <string>

#include "create_person_dto.h"

namespace application::ports {

/*!
 * \brief Driven port (contract) between the use cases and storage.
 *
 * The use cases only know this interface. "Where" is a plain string
 * (a file path for IOFileAdapter, it could be a URL or a table name
 * for another adapter); "how" is decided by the adapter.
 */
class IPersonStoragePort
{
public:
    virtual ~IPersonStoragePort() = default;

    /*!
     * \brief Saves the person to \a destination.
     *        On failure returns false and fills \a error.
     */
    virtual bool save(const dto::CreatePersonDTO &person, const std::string &destination,
                      std::string &error) = 0;

    /*!
     * \brief Loads a person from \a source.
     *        On failure returns std::nullopt and fills \a error.
     */
    virtual std::optional<dto::CreatePersonDTO> load(const std::string &source,
                                                     std::string &error) = 0;

    /*!
     * \brief Returns true if something is stored at \a location.
     */
    virtual bool exists(const std::string &location) = 0;

    /*!
     * \brief Removes what is stored at \a location.
     *        On failure returns false and fills \a error.
     */
    virtual bool remove(const std::string &location, std::string &error) = 0;
};

} // namespace application::ports

#endif // I_PERSON_STORAGE_PORT_H
