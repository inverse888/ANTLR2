#include "io_file_adapter.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>

namespace adapters::storage {

namespace {

const char *const KeyVersion = "version";
const char *const KeyPerson = "person";
const char *const KeyLastName = "lastName";
const char *const KeyFirstName = "firstName";
const char *const KeyMiddleName = "middleName";
const char *const KeyEmail = "email";

QJsonObject toJson(const application::dto::CreatePersonDTO &person)
{
    QJsonObject object;
    object.insert(KeyLastName, QString::fromStdString(person.lastName));
    object.insert(KeyFirstName, QString::fromStdString(person.firstName));
    object.insert(KeyMiddleName, QString::fromStdString(person.middleName));
    object.insert(KeyEmail, QString::fromStdString(person.email));
    return object;
}

bool readString(const QJsonObject &object, const char *key, bool required,
                std::string &out, std::string &error)
{
    const QJsonValue value = object.value(key);
    if (value.isUndefined() && !required) {
        out.clear();
        return true;
    }
    if (!value.isString()) {
        error = std::string("field \"") + key + "\" is missing or not a string";
        return false;
    }
    out = value.toString().toStdString();
    return true;
}

} // namespace

bool IOFileAdapter::save(const application::dto::CreatePersonDTO &person,
                         const std::string &destination, std::string &error)
{
    const QString path = QString::fromStdString(destination);

    QDir dir = QFileInfo(path).absoluteDir();
    if (!dir.exists() && !dir.mkpath(".")) {
        error = "cannot create directory: " + dir.absolutePath().toStdString();
        return false;
    }

    QJsonObject root;
    root.insert(KeyVersion, FormatVersion);
    root.insert(KeyPerson, toJson(person));
    const QByteArray data = QJsonDocument(root).toJson(QJsonDocument::Indented);

    // QSaveFile writes to a temporary file and renames it on commit(),
    // so a crash in the middle never leaves a half-written JSON file.
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        error = "cannot open file for writing: " + file.errorString().toStdString();
        return false;
    }
    if (file.write(data) != data.size() || !file.commit()) {
        error = "cannot write file: " + file.errorString().toStdString();
        return false;
    }
    return true;
}

std::optional<application::dto::CreatePersonDTO> IOFileAdapter::load(const std::string &source,
                                                                     std::string &error)
{
    QFile file(QString::fromStdString(source));
    if (!file.open(QIODevice::ReadOnly)) {
        error = "cannot open file for reading: " + file.errorString().toStdString();
        return std::nullopt;
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        error = "invalid JSON at offset " + std::to_string(parseError.offset) + ": "
                + parseError.errorString().toStdString();
        return std::nullopt;
    }
    if (!document.isObject()) {
        error = "JSON root is not an object";
        return std::nullopt;
    }

    const QJsonObject root = document.object();
    const int version = root.value(KeyVersion).toInt(-1);
    if (version != FormatVersion) {
        error = "unsupported format version: " + std::to_string(version);
        return std::nullopt;
    }
    if (!root.value(KeyPerson).isObject()) {
        error = "field \"person\" is missing or not an object";
        return std::nullopt;
    }

    const QJsonObject object = root.value(KeyPerson).toObject();
    application::dto::CreatePersonDTO person;
    if (!readString(object, KeyLastName, true, person.lastName, error)
        || !readString(object, KeyFirstName, true, person.firstName, error)
        || !readString(object, KeyMiddleName, false, person.middleName, error)
        || !readString(object, KeyEmail, true, person.email, error)) {
        return std::nullopt;
    }
    return person;
}

bool IOFileAdapter::exists(const std::string &location)
{
    return QFileInfo(QString::fromStdString(location)).isFile();
}

bool IOFileAdapter::remove(const std::string &location, std::string &error)
{
    QFile file(QString::fromStdString(location));
    if (!file.remove()) {
        error = "cannot remove file: " + file.errorString().toStdString();
        return false;
    }
    return true;
}

} // namespace adapters::storage
