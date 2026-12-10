#include <QtTest>
#include <QApplication>
#include <QLabel>
#include <QPushButton>

#include "base_window.h"
#include "themes.h"

using namespace presentation::themes;

class TestThemes : public QObject
{
    Q_OBJECT

private slots:
    void subprojectsHaveTheirOwnAccent();
    void styleSheetHasNoPlaceholdersLeft();
    void saveButtonIsPaintedWithTheAccent_data();
    void saveButtonIsPaintedWithTheAccent();
    void errorStatusGetsErrorState();

private:
    static QColor centerColor(QWidget *widget)
    {
        const QImage image = widget->grab().toImage();
        return image.pixelColor(image.width() / 6, image.height() / 2);
    }
};

void TestThemes::subprojectsHaveTheirOwnAccent()
{
    QCOMPARE(accentFor("sender").normal, QColor("#41cd52"));
    QCOMPARE(accentFor("receiver").normal, QColor("#2d7ff9"));
    QCOMPARE(accentFor("anything_else").normal, defaultAccent().normal);
}

void TestThemes::styleSheetHasNoPlaceholdersLeft()
{
    const QString qss = styleSheet(accentFor("receiver"));
    QVERIFY(!qss.isEmpty());
    QVERIFY(!qss.contains('@'));
    QVERIFY(qss.contains("#2d7ff9"));
}

void TestThemes::saveButtonIsPaintedWithTheAccent_data()
{
    QTest::addColumn<QString>("subproject");
    QTest::newRow("sender") << "sender";
    QTest::newRow("receiver") << "receiver";
}

void TestThemes::saveButtonIsPaintedWithTheAccent()
{
    QFETCH(QString, subproject);
    apply(*qApp, subproject);
    BaseWindow window;
    window.init();
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    const QColor painted = centerColor(window.findChild<QPushButton *>("saveButton"));
    QCOMPARE(painted, accentFor(subproject).normal);
}

void TestThemes::errorStatusGetsErrorState()
{
    BaseWindow window;
    window.init();
    window.showError("bad");
    QCOMPARE(window.findChild<QLabel *>("statusLabel")->property("state").toString(), QString("error"));
    window.showSaved("/tmp/p.json");
    QCOMPARE(window.findChild<QLabel *>("statusLabel")->property("state").toString(), QString("ok"));
}

QTEST_MAIN(TestThemes)
#include "tst_themes.moc"
