#include <QtTest>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include "io_file_adapter.h"

using adapters::storage::IOFileAdapter;
using application::dto::CreatePersonDTO;

class TestIOFileAdapter : public QObject
{
    Q_OBJECT

private slots:
    void roundTripKeepsCyrillic();
    void writesExpectedJsonStructure();
    void createsMissingDirectory();
    void middleNameMayBeAbsent();
    void loadReportsMissingFile();
    void loadReportsMalformedJson();
    void loadReportsWrongVersion();
    void loadReportsNonStringField();
    void existsReflectsFile();
    void removeDeletesFile();
    void removeReportsMissingFile();

private:
    static QString writeRaw(const QTemporaryDir &dir, const QByteArray &data);
};

QString TestIOFileAdapter::writeRaw(const QTemporaryDir &dir, const QByteArray &data)
{
    const QString path = dir.filePath("person.json");
    QFile file(path);
    if (file.open(QIODevice::WriteOnly))
        file.write(data);
    return path;
}

void TestIOFileAdapter::roundTripKeepsCyrillic()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    IOFileAdapter adapter;
    const std::string path = dir.filePath("person.json").toStdString();
    const CreatePersonDTO person{"Иванов", "Иван", "Иванович", "ivanov@mail.ru"};

    std::string error;
    QVERIFY2(adapter.save(person, path, error), error.c_str());
    const auto loaded = adapter.load(path, error);

    QVERIFY2(loaded.has_value(), error.c_str());
    QCOMPARE(QString::fromStdString(loaded->lastName), QString("Иванов"));
    QCOMPARE(QString::fromStdString(loaded->firstName), QString("Иван"));
    QCOMPARE(QString::fromStdString(loaded->middleName), QString("Иванович"));
    QCOMPARE(QString::fromStdString(loaded->email), QString("ivanov@mail.ru"));
}

void TestIOFileAdapter::writesExpectedJsonStructure()
{
    QTemporaryDir dir;
    const QString filePath = dir.filePath("person.json");
    IOFileAdapter adapter;
    const std::string path = filePath.toStdString();
    std::string error;
    QVERIFY(adapter.save({"Петров", "Пётр", "Петрович", "petrov@mail.ru"}, path, error));

    QFile file(filePath);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonObject root = QJsonDocument::fromJson(file.readAll()).object();

    QCOMPARE(root.value("version").toInt(), IOFileAdapter::FormatVersion);
    const QJsonObject person = root.value("person").toObject();
    QCOMPARE(person.value("lastName").toString(), QString("Петров"));
    QCOMPARE(person.value("email").toString(), QString("petrov@mail.ru"));
}

void TestIOFileAdapter::createsMissingDirectory()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    const std::string path = dir.filePath("a/b/person.json").toStdString();
    std::string error;
    QVERIFY2(adapter.save({"A", "B", "", "a@b.ru"}, path, error), error.c_str());
    QVERIFY(QFile::exists(dir.filePath("a/b/person.json")));
}

void TestIOFileAdapter::middleNameMayBeAbsent()
{
    QTemporaryDir dir;
    const QString filePath = writeRaw(dir,
        R"({"version":1,"person":{"lastName":"Smith","firstName":"John","email":"j@x.com"}})");
    IOFileAdapter adapter;
    const std::string path = filePath.toStdString();
    std::string error;
    const auto loaded = adapter.load(path, error);
    QVERIFY2(loaded.has_value(), error.c_str());
    QVERIFY(loaded->middleName.empty());
}

void TestIOFileAdapter::loadReportsMissingFile()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    const std::string path = dir.filePath("nope.json").toStdString();
    std::string error;
    QVERIFY(!adapter.load(path, error).has_value());
    QVERIFY(QString::fromStdString(error).startsWith("cannot open file for reading"));
}

void TestIOFileAdapter::loadReportsMalformedJson()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    const std::string path = writeRaw(dir, "{\"version\": 1, ").toStdString();
    std::string error;
    QVERIFY(!adapter.load(path, error).has_value());
    QVERIFY(QString::fromStdString(error).startsWith("invalid JSON at offset"));
}

void TestIOFileAdapter::loadReportsWrongVersion()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    const std::string path = writeRaw(dir, R"({"version":2,"person":{}})").toStdString();
    std::string error;
    QVERIFY(!adapter.load(path, error).has_value());
    QCOMPARE(QString::fromStdString(error), QString("unsupported format version: 2"));
}

void TestIOFileAdapter::loadReportsNonStringField()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    const std::string path = writeRaw(dir,
        R"({"version":1,"person":{"lastName":42,"firstName":"J","email":"j@x.com"}})").toStdString();
    std::string error;
    QVERIFY(!adapter.load(path, error).has_value());
    QCOMPARE(QString::fromStdString(error),
             QString("field \"lastName\" is missing or not a string"));
}

void TestIOFileAdapter::existsReflectsFile()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    const std::string path = dir.filePath("person.json").toStdString();
    QVERIFY(!adapter.exists(path));
    QVERIFY(!adapter.exists(dir.path().toStdString())); // a directory is not a record
    std::string error;
    QVERIFY(adapter.save({"A", "B", "", "a@b.ru"}, path, error));
    QVERIFY(adapter.exists(path));
}

void TestIOFileAdapter::removeDeletesFile()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    const std::string path = dir.filePath("person.json").toStdString();
    std::string error;
    QVERIFY(adapter.save({"A", "B", "", "a@b.ru"}, path, error));
    QVERIFY2(adapter.remove(path, error), error.c_str());
    QVERIFY(!QFile::exists(QString::fromStdString(path)));
}

void TestIOFileAdapter::removeReportsMissingFile()
{
    QTemporaryDir dir;
    IOFileAdapter adapter;
    std::string error;
    QVERIFY(!adapter.remove(dir.filePath("nope.json").toStdString(), error));
    QVERIFY(QString::fromStdString(error).startsWith("cannot remove file"));
}

QTEST_APPLESS_MAIN(TestIOFileAdapter)
#include "tst_io_file_adapter.moc"
