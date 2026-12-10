#include <QtTest>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

#include "base_window.h"

class TestBaseWindow : public QObject
{
    Q_OBJECT

private slots:
    void hasNonEmptyWindowTitle();
    void setStatusTextUpdatesLabel();
    void saveButtonEmitsTypedValues();
    void loadButtonEmitsFilePath();
    void showPersonFillsFields();
    void showErrorPrefixesStatus();
    void updateButtonEmitsTypedValues();
    void deleteButtonEmitsFilePath();
    void showDeletedClearsFields();

private:
    static QLineEdit *edit(BaseWindow &window, const char *name)
    {
        return window.findChild<QLineEdit *>(name);
    }
};

void TestBaseWindow::hasNonEmptyWindowTitle()
{
    BaseWindow window;
    window.init();
    QVERIFY(!window.windowTitle().isEmpty());
}

void TestBaseWindow::setStatusTextUpdatesLabel()
{
    BaseWindow window;
    window.init();
    window.setStatusText("Working");
    QLabel *label = window.findChild<QLabel *>("statusLabel");
    QVERIFY(label != nullptr);
    QCOMPARE(label->text(), QString("Working"));
}

void TestBaseWindow::saveButtonEmitsTypedValues()
{
    BaseWindow window;
    window.init();
    edit(window, "lastNameEdit")->setText("Иванов");
    edit(window, "firstNameEdit")->setText("Иван");
    edit(window, "middleNameEdit")->setText("Иванович");
    edit(window, "emailEdit")->setText("ivanov@mail.ru");
    window.setFilePath("/tmp/person.json");
    QSignalSpy spy(&window, &BaseWindow::saveRequested);

    QTest::mouseClick(window.findChild<QPushButton *>("saveButton"), Qt::LeftButton);

    QCOMPARE(spy.count(), 1);
    const QList<QVariant> args = spy.takeFirst();
    QCOMPARE(args.at(0).toString(), QString("Иванов"));
    QCOMPARE(args.at(1).toString(), QString("Иван"));
    QCOMPARE(args.at(2).toString(), QString("Иванович"));
    QCOMPARE(args.at(3).toString(), QString("ivanov@mail.ru"));
    QCOMPARE(args.at(4).toString(), QString("/tmp/person.json"));
}

void TestBaseWindow::loadButtonEmitsFilePath()
{
    BaseWindow window;
    window.init();
    window.setFilePath("/tmp/person.json");
    QSignalSpy spy(&window, &BaseWindow::loadRequested);

    QTest::mouseClick(window.findChild<QPushButton *>("loadButton"), Qt::LeftButton);

    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QString("/tmp/person.json"));
}

void TestBaseWindow::showPersonFillsFields()
{
    BaseWindow window;
    window.init();
    window.showPerson("Петров", "Пётр", "Петрович", "petrov@mail.ru");
    QCOMPARE(edit(window, "lastNameEdit")->text(), QString("Петров"));
    QCOMPARE(edit(window, "emailEdit")->text(), QString("petrov@mail.ru"));
}

void TestBaseWindow::showErrorPrefixesStatus()
{
    BaseWindow window;
    window.init();
    window.showError("email is invalid: bad");
    QCOMPARE(window.statusText(), QString("Ошибка: email is invalid: bad"));
}

void TestBaseWindow::updateButtonEmitsTypedValues()
{
    BaseWindow window;
    window.init();
    edit(window, "lastNameEdit")->setText("Иванов");
    edit(window, "emailEdit")->setText("new@mail.ru");
    window.setFilePath("/tmp/person.json");
    QSignalSpy spy(&window, &BaseWindow::updateRequested);

    QTest::mouseClick(window.findChild<QPushButton *>("updateButton"), Qt::LeftButton);

    QCOMPARE(spy.count(), 1);
    const QList<QVariant> args = spy.takeFirst();
    QCOMPARE(args.at(0).toString(), QString("Иванов"));
    QCOMPARE(args.at(3).toString(), QString("new@mail.ru"));
    QCOMPARE(args.at(4).toString(), QString("/tmp/person.json"));
}

void TestBaseWindow::deleteButtonEmitsFilePath()
{
    BaseWindow window;
    window.init();
    window.setFilePath("/tmp/person.json");
    QSignalSpy spy(&window, &BaseWindow::deleteRequested);

    QTest::mouseClick(window.findChild<QPushButton *>("deleteButton"), Qt::LeftButton);

    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QString("/tmp/person.json"));
}

void TestBaseWindow::showDeletedClearsFields()
{
    BaseWindow window;
    window.init();
    window.showPerson("Петров", "Пётр", "Петрович", "petrov@mail.ru");
    window.showDeleted("/tmp/person.json");
    QVERIFY(edit(window, "lastNameEdit")->text().isEmpty());
    QVERIFY(edit(window, "emailEdit")->text().isEmpty());
    QCOMPARE(window.statusText(), QString("Удалено: /tmp/person.json"));
}

QTEST_MAIN(TestBaseWindow)
#include "tst_base_window.moc"
