#ifndef PERSON_CONTROLLER_H
#define PERSON_CONTROLLER_H

#include <QObject>
#include <QString>

#include "i_create_person_data_use_case.h"
#include "i_delete_person_data_use_case.h"
#include "i_read_person_data_use_case.h"
#include "i_update_person_data_use_case.h"

namespace adapters::controllers {

/*!
 * \brief Driving adapter: turns Qt signals from the UI into use case calls.
 *
 * Works only with the use case contracts (input ports) from
 * application/interfaces. Converts QString to Params, runs the use case
 * and reports the Result back as Qt signals. Knows neither widgets nor JSON.
 */
class PersonController : public QObject
{
    Q_OBJECT

public:
    PersonController(application::interfaces::ICreatePersonDataUseCase &createUseCase,
                     application::interfaces::IReadPersonDataUseCase &readUseCase,
                     application::interfaces::IUpdatePersonDataUseCase &updateUseCase,
                     application::interfaces::IDeletePersonDataUseCase &deleteUseCase,
                     QObject *parent = nullptr);

public slots:
    void createPerson(const QString &lastName, const QString &firstName,
                      const QString &middleName, const QString &email,
                      const QString &destination);
    void readPerson(const QString &source);
    void updatePerson(const QString &lastName, const QString &firstName,
                      const QString &middleName, const QString &email,
                      const QString &location);
    void deletePerson(const QString &location);

signals:
    void personSaved(const QString &destination);
    void personLoaded(const QString &lastName, const QString &firstName,
                      const QString &middleName, const QString &email);
    void personUpdated(const QString &location);
    void personDeleted(const QString &location);
    void failed(const QString &error);

private:
    application::interfaces::ICreatePersonDataUseCase &m_createUseCase;
    application::interfaces::IReadPersonDataUseCase &m_readUseCase;
    application::interfaces::IUpdatePersonDataUseCase &m_updateUseCase;
    application::interfaces::IDeletePersonDataUseCase &m_deleteUseCase;
};

} // namespace adapters::controllers

#endif // PERSON_CONTROLLER_H
