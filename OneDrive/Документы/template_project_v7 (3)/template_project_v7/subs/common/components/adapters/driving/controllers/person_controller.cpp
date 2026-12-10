#include "person_controller.h"

namespace adapters::controllers {

using namespace application::interfaces;

PersonController::PersonController(ICreatePersonDataUseCase &createUseCase,
                                   IReadPersonDataUseCase &readUseCase,
                                   IUpdatePersonDataUseCase &updateUseCase,
                                   IDeletePersonDataUseCase &deleteUseCase, QObject *parent)
    : QObject(parent)
    , m_createUseCase(createUseCase)
    , m_readUseCase(readUseCase)
    , m_updateUseCase(updateUseCase)
    , m_deleteUseCase(deleteUseCase)
{
}

void PersonController::createPerson(const QString &lastName, const QString &firstName,
                                    const QString &middleName, const QString &email,
                                    const QString &destination)
{
    const auto result = m_createUseCase.execute({lastName.toStdString(), firstName.toStdString(),
                                                 middleName.toStdString(), email.toStdString(),
                                                 destination.toStdString()});
    if (result.success)
        emit personSaved(destination.trimmed());
    else
        emit failed(QString::fromStdString(result.error));
}

void PersonController::readPerson(const QString &source)
{
    const auto result = m_readUseCase.execute({source.toStdString()});
    if (!result.success) {
        emit failed(QString::fromStdString(result.error));
        return;
    }
    emit personLoaded(QString::fromStdString(result.person.lastName),
                      QString::fromStdString(result.person.firstName),
                      QString::fromStdString(result.person.middleName),
                      QString::fromStdString(result.person.email));
}

void PersonController::updatePerson(const QString &lastName, const QString &firstName,
                                    const QString &middleName, const QString &email,
                                    const QString &location)
{
    const auto result = m_updateUseCase.execute({lastName.toStdString(), firstName.toStdString(),
                                                 middleName.toStdString(), email.toStdString(),
                                                 location.toStdString()});
    if (result.success)
        emit personUpdated(location.trimmed());
    else
        emit failed(QString::fromStdString(result.error));
}

void PersonController::deletePerson(const QString &location)
{
    const auto result = m_deleteUseCase.execute({location.toStdString()});
    if (result.success)
        emit personDeleted(location.trimmed());
    else
        emit failed(QString::fromStdString(result.error));
}

} // namespace adapters::controllers
