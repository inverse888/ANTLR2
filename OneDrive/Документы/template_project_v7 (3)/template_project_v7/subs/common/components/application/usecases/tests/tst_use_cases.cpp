#include <QtTest>

#include "create_person_data_use_case.h"
#include "delete_person_data_use_case.h"
#include "read_person_data_use_case.h"
#include "update_person_data_use_case.h"

using namespace application;

// In-memory port: lets the use cases be tested without files or Qt JSON.
class FakeStorage : public ports::IPersonStoragePort
{
public:
    bool save(const dto::CreatePersonDTO &person, const std::string &destination,
              std::string &error) override
    {
        ++saveCalls;
        lastDestination = destination;
        if (failSave) {
            error = "disk is full";
            return false;
        }
        stored[destination] = person;
        return true;
    }

    std::optional<dto::CreatePersonDTO> load(const std::string &source, std::string &error) override
    {
        const auto it = stored.find(source);
        if (it == stored.end()) {
            error = "nothing stored";
            return std::nullopt;
        }
        return it->second;
    }

    bool exists(const std::string &location) override { return stored.count(location) > 0; }

    bool remove(const std::string &location, std::string &error) override
    {
        if (stored.erase(location) == 0) {
            error = "nothing stored";
            return false;
        }
        return true;
    }

    std::map<std::string, dto::CreatePersonDTO> stored;
    std::string lastDestination;
    bool failSave = false;
    int saveCalls = 0;
};

static const dto::CreatePersonDTO Ivanov{"Иванов", "Иван", "Иванович", "ivanov@mail.ru"};

class TestUseCases : public QObject
{
    Q_OBJECT

private slots:
    // Create
    void createSavesTrimmedPersonToDestination();
    void createAllowsEmptyMiddleName();
    void createRejectsEmptyLastName();
    void createRejectsEmptyFirstName();
    void createRejectsInvalidEmail_data();
    void createRejectsInvalidEmail();
    void createRejectsEmptyDestination();
    void createReportsStorageError();
    void createOverwritesByDefault();
    void createKeepsExistingWhenOverwriteIsOff();
    void createWorksThroughInterface();
    // Read
    void readReturnsStoredPerson();
    void readRejectsEmptySource();
    void readReportsMissingData();
    void readRejectsInvalidStoredData();
    // Update
    void updateReplacesExistingPerson();
    void updateRejectsMissingRecord();
    void updateRejectsInvalidData();
    // Delete
    void deleteRemovesRecord();
    void deleteRejectsMissingRecord();
    void deleteRejectsEmptyLocation();
};

void TestUseCases::createSavesTrimmedPersonToDestination()
{
    FakeStorage storage;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute(
        {"  Иванов ", "Иван", " Иванович", " ivanov@mail.ru ", " out/person.json "});

    QVERIFY2(result.success, result.error.c_str());
    const auto &saved = storage.stored.at("out/person.json");
    QCOMPARE(QString::fromStdString(saved.lastName), QString("Иванов"));
    QCOMPARE(QString::fromStdString(saved.middleName), QString("Иванович"));
    QCOMPARE(QString::fromStdString(saved.email), QString("ivanov@mail.ru"));
}

void TestUseCases::createAllowsEmptyMiddleName()
{
    FakeStorage storage;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Smith", "John", "", "john@example.com", "p.json"});

    QVERIFY2(result.success, result.error.c_str());
    QVERIFY(storage.stored.at("p.json").middleName.empty());
}

void TestUseCases::createRejectsEmptyLastName()
{
    FakeStorage storage;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"   ", "Иван", "Иванович", "ivanov@mail.ru", "p.json"});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("last name is empty"));
    QCOMPARE(storage.saveCalls, 0);
}

void TestUseCases::createRejectsEmptyFirstName()
{
    FakeStorage storage;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Иванов", "", "Иванович", "ivanov@mail.ru", "p.json"});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("first name is empty"));
    QCOMPARE(storage.saveCalls, 0);
}

void TestUseCases::createRejectsInvalidEmail_data()
{
    QTest::addColumn<QString>("email");
    QTest::newRow("no at") << "ivanov.mail.ru";
    QTest::newRow("two at") << "a@b@mail.ru";
    QTest::newRow("empty local") << "@mail.ru";
    QTest::newRow("no dot") << "ivanov@mailru";
    QTest::newRow("dot at end") << "ivanov@mail.";
    QTest::newRow("space") << "iva nov@mail.ru";
}

void TestUseCases::createRejectsInvalidEmail()
{
    QFETCH(QString, email);
    FakeStorage storage;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result =
        useCase.execute({"Иванов", "Иван", "Иванович", email.toStdString(), "p.json"});

    QVERIFY(!result.success);
    QVERIFY(QString::fromStdString(result.error).startsWith("email is invalid"));
    QCOMPARE(storage.saveCalls, 0);
}

void TestUseCases::createRejectsEmptyDestination()
{
    FakeStorage storage;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Иванов", "Иван", "Иванович", "ivanov@mail.ru", "  "});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("destination is empty"));
    QCOMPARE(storage.saveCalls, 0);
}

void TestUseCases::createReportsStorageError()
{
    FakeStorage storage;
    storage.failSave = true;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Иванов", "Иван", "Иванович", "ivanov@mail.ru", "p.json"});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("disk is full"));
}

void TestUseCases::createOverwritesByDefault()
{
    FakeStorage storage;
    storage.stored["p.json"] = Ivanov;
    usecases::CreatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Петров", "Пётр", "", "petrov@mail.ru", "p.json"});

    QVERIFY2(result.success, result.error.c_str());
    QCOMPARE(QString::fromStdString(storage.stored.at("p.json").lastName), QString("Петров"));
}

void TestUseCases::createKeepsExistingWhenOverwriteIsOff()
{
    FakeStorage storage;
    storage.stored["p.json"] = Ivanov;
    usecases::CreatePersonDataUseCase useCase(storage);
    interfaces::CreatePersonDataOptions options;
    options.overwriteExisting = false;

    const auto result =
        useCase.execute({"Петров", "Пётр", "", "petrov@mail.ru", "p.json"}, options);

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("destination already exists: p.json"));
    QCOMPARE(QString::fromStdString(storage.stored.at("p.json").lastName), QString("Иванов"));
}

void TestUseCases::createWorksThroughInterface()
{
    FakeStorage storage;
    usecases::CreatePersonDataUseCase concrete(storage);
    interfaces::ICreatePersonDataUseCase &useCase = concrete;

    const auto result = useCase.execute({"Иванов", "Иван", "", "ivanov@mail.ru", "p.json"});

    QVERIFY2(result.success, result.error.c_str());
}

void TestUseCases::readReturnsStoredPerson()
{
    FakeStorage storage;
    storage.stored["in/person.json"] = dto::CreatePersonDTO{"Петров", "Пётр", "Петрович", "petrov@mail.ru"};
    usecases::ReadPersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"in/person.json"});

    QVERIFY2(result.success, result.error.c_str());
    QCOMPARE(QString::fromStdString(result.person.firstName), QString("Пётр"));
}

void TestUseCases::readRejectsEmptySource()
{
    FakeStorage storage;
    usecases::ReadPersonDataUseCase useCase(storage);

    const auto result = useCase.execute({""});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("source is empty"));
}

void TestUseCases::readReportsMissingData()
{
    FakeStorage storage;
    usecases::ReadPersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"p.json"});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("nothing stored"));
}

void TestUseCases::readRejectsInvalidStoredData()
{
    FakeStorage storage;
    storage.stored["p.json"] = dto::CreatePersonDTO{"Петров", "Пётр", "", "not-an-email"};
    usecases::ReadPersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"p.json"});

    QVERIFY(!result.success);
    QVERIFY(QString::fromStdString(result.error).startsWith("email is invalid"));
}

void TestUseCases::updateReplacesExistingPerson()
{
    FakeStorage storage;
    storage.stored["p.json"] = Ivanov;
    usecases::UpdatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Иванов", "Иван", "Петрович", " new@mail.ru ", "p.json"});

    QVERIFY2(result.success, result.error.c_str());
    QCOMPARE(QString::fromStdString(storage.stored.at("p.json").middleName), QString("Петрович"));
    QCOMPARE(QString::fromStdString(storage.stored.at("p.json").email), QString("new@mail.ru"));
}

void TestUseCases::updateRejectsMissingRecord()
{
    FakeStorage storage;
    usecases::UpdatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Иванов", "Иван", "", "ivanov@mail.ru", "p.json"});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("nothing to update: p.json"));
    QCOMPARE(storage.saveCalls, 0);
}

void TestUseCases::updateRejectsInvalidData()
{
    FakeStorage storage;
    storage.stored["p.json"] = Ivanov;
    usecases::UpdatePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"Иванов", "Иван", "", "bad", "p.json"});

    QVERIFY(!result.success);
    QVERIFY(QString::fromStdString(result.error).startsWith("email is invalid"));
    QCOMPARE(QString::fromStdString(storage.stored.at("p.json").email), QString("ivanov@mail.ru"));
}

void TestUseCases::deleteRemovesRecord()
{
    FakeStorage storage;
    storage.stored["p.json"] = Ivanov;
    usecases::DeletePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"p.json"});

    QVERIFY2(result.success, result.error.c_str());
    QVERIFY(storage.stored.empty());
}

void TestUseCases::deleteRejectsMissingRecord()
{
    FakeStorage storage;
    usecases::DeletePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({"p.json"});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("nothing to delete: p.json"));
}

void TestUseCases::deleteRejectsEmptyLocation()
{
    FakeStorage storage;
    usecases::DeletePersonDataUseCase useCase(storage);

    const auto result = useCase.execute({" "});

    QVERIFY(!result.success);
    QCOMPARE(QString::fromStdString(result.error), QString("location is empty"));
}

QTEST_APPLESS_MAIN(TestUseCases)
#include "tst_use_cases.moc"
