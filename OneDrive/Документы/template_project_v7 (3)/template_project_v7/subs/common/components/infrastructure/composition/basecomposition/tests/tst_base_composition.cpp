#include <QtTest>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QPushButton>
#include <QTemporaryDir>

#include "base_composition.h"

// Whole chain: button -> coordinator -> controller -> use case -> IOFileAdapter -> JSON.
class TestBaseComposition : public QObject
{
    Q_OBJECT

private slots:
    void saveButtonWritesJsonFile();
    void loadButtonRestoresFields();
    void invalidEmailShowsErrorAndWritesNothing();
    void defaultPathIsJsonInAppData();
    void updateButtonRewritesFile();
    void updateWithoutFileShowsError();
    void deleteButtonRemovesFileAndClearsFields();

private:
    static QLineEdit *edit(BaseWindow &window, const char *name)
    {
        return window.findChild<QLineEdit *>(name);
    }
    static void click(BaseWindow &window, const char *name)
    {
        QTest::mouseClick(window.findChild<QPushButton *>(name), Qt::LeftButton);
    }
    static void fill(BaseWindow &window, const QString &email)
    {
        edit(window, "lastNameEdit")->setText("Иванов");
        edit(window, "firstNameEdit")->setText("Иван");
        edit(window, "middleNameEdit")->setText("Иванович");
        edit(window, "emailEdit")->setText(email);
    }
};

void TestBaseComposition::saveButtonWritesJsonFile()
{
    QTemporaryDir dir;
    const QString path = dir.filePath("out/person.json");
    BaseComposition composition("test", path);
    composition.init();
    fill(composition.window(), "ivanov@mail.ru");

    click(composition.window(), "saveButton");

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonObject person = QJsonDocument::fromJson(file.readAll()).object().value("person").toObject();
    QCOMPARE(person.value("lastName").toString(), QString("Иванов"));
    QCOMPARE(person.value("middleName").toString(), QString("Иванович"));
    QCOMPARE(person.value("email").toString(), QString("ivanov@mail.ru"));
    QCOMPARE(composition.window().statusText(), QString("Сохранено в %1").arg(path));
}

void TestBaseComposition::loadButtonRestoresFields()
{
    QTemporaryDir dir;
    const QString path = dir.filePath("person.json");
    BaseComposition composition("test", path);
    composition.init();
    fill(composition.window(), "ivanov@mail.ru");
    click(composition.window(), "saveButton");

    composition.window().showPerson("", "", "", "");
    click(composition.window(), "loadButton");

    QCOMPARE(edit(composition.window(), "lastNameEdit")->text(), QString("Иванов"));
    QCOMPARE(edit(composition.window(), "firstNameEdit")->text(), QString("Иван"));
    QCOMPARE(edit(composition.window(), "emailEdit")->text(), QString("ivanov@mail.ru"));
}

void TestBaseComposition::invalidEmailShowsErrorAndWritesNothing()
{
    QTemporaryDir dir;
    const QString path = dir.filePath("person.json");
    BaseComposition composition("test", path);
    composition.init();
    fill(composition.window(), "not-an-email");

    click(composition.window(), "saveButton");

    QVERIFY(!QFile::exists(path));
    QVERIFY(composition.window().statusText().startsWith("Ошибка: email is invalid"));
}

void TestBaseComposition::defaultPathIsJsonInAppData()
{
    QCoreApplication::setOrganizationName("QtProject");
    QCoreApplication::setApplicationName("composition_test");
    const QString path = defaultPersonFilePath();
    QVERIFY(path.endsWith("/person.json"));
    QVERIFY(path.contains("QtProject"));
}

void TestBaseComposition::updateButtonRewritesFile()
{
    QTemporaryDir dir;
    const QString path = dir.filePath("person.json");
    BaseComposition composition("test", path);
    composition.init();
    fill(composition.window(), "ivanov@mail.ru");
    click(composition.window(), "saveButton");

    edit(composition.window(), "emailEdit")->setText("new@mail.ru");
    click(composition.window(), "updateButton");

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonObject person = QJsonDocument::fromJson(file.readAll()).object().value("person").toObject();
    QCOMPARE(person.value("email").toString(), QString("new@mail.ru"));
    QCOMPARE(composition.window().statusText(), QString("Изменено в %1").arg(path));
}

void TestBaseComposition::updateWithoutFileShowsError()
{
    QTemporaryDir dir;
    const QString path = dir.filePath("person.json");
    BaseComposition composition("test", path);
    composition.init();
    fill(composition.window(), "ivanov@mail.ru");

    click(composition.window(), "updateButton");

    QVERIFY(!QFile::exists(path));
    QCOMPARE(composition.window().statusText(), QString("Ошибка: nothing to update: %1").arg(path));
}

void TestBaseComposition::deleteButtonRemovesFileAndClearsFields()
{
    QTemporaryDir dir;
    const QString path = dir.filePath("person.json");
    BaseComposition composition("test", path);
    composition.init();
    fill(composition.window(), "ivanov@mail.ru");
    click(composition.window(), "saveButton");

    click(composition.window(), "deleteButton");

    QVERIFY(!QFile::exists(path));
    QVERIFY(edit(composition.window(), "lastNameEdit")->text().isEmpty());
    QCOMPARE(composition.window().statusText(), QString("Удалено: %1").arg(path));
}

QTEST_MAIN(TestBaseComposition)
#include "tst_base_composition.moc"
