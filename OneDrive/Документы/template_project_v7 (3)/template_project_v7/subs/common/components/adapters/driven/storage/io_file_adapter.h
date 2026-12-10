#ifndef IO_FILE_ADAPTER_H
#define IO_FILE_ADAPTER_H

#include <optional>
#include <string>

#include "i_person_storage_port.h"

namespace adapters::storage {

/*!
 * \brief Driven adapter: stores person data in a JSON file.
 *
 * Implements IPersonStoragePort with QFile/QSaveFile and QJsonDocument.
 * Qt is used only in io_file_adapter.cpp, so the header (and every code
 * that includes it) stays independent of Qt.
 *
 * File format:
 * \code
 * {
 *     "version": 1,
 *     "person": {
 *         "lastName": "...",
 *         "firstName": "...",
 *         "middleName": "...",
 *         "email": "..."
 *     }
 * }
 * \endcode
 */
class IOFileAdapter : public application::ports::IPersonStoragePort
{
public:
    static constexpr int FormatVersion = 1;

    /*!
     * \brief Writes \a person to the JSON file \a destination
     *        (missing directories are created).
     */
    bool save(const application::dto::CreatePersonDTO &person, const std::string &destination,
              std::string &error) override;

    /*!
     * \brief Reads a person from the JSON file \a source.
     */
    std::optional<application::dto::CreatePersonDTO> load(const std::string &source,
                                                          std::string &error) override;

    /*!
     * \brief Returns true if \a location is an existing file.
     */
    bool exists(const std::string &location) override;

    /*!
     * \brief Deletes the file \a location.
     */
    bool remove(const std::string &location, std::string &error) override;
};

} // namespace adapters::storage

#endif // IO_FILE_ADAPTER_H
