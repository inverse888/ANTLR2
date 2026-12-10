#include <QtTest>
#include <QApplication>
#include <QStandardPaths>
#include <QTimer>

#include "base_bootstrap.h"

class TestBaseBootstrap : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void runSetsApplicationNames();
    void runReturnsExitCodeOfEventLoop();
    void organizationCanBeChanged();
};

void TestBaseBootstrap::initTestCase()
{
    // Keeps the test away from the real data folder of the user.
    QStandardPaths::setTestModeEnabled(true);
}

void TestBaseBootstrap::runSetsApplicationNames()
{
    auto &app = *qobject_cast<QApplication *>(QCoreApplication::instance());
    BaseBootstrap bootstrap(app, "sender", "Sender");
    bootstrap.init();

    QTimer::singleShot(0, &app, &QCoreApplication::quit);
    bootstrap.run();

    QCOMPARE(QCoreApplication::applicationName(), QString("sender"));
    QCOMPARE(QCoreApplication::organizationName(), QString("QtProject"));
}

void TestBaseBootstrap::runReturnsExitCodeOfEventLoop()
{
    auto &app = *qobject_cast<QApplication *>(QCoreApplication::instance());
    BaseBootstrap bootstrap(app, "receiver", "Receiver");
    bootstrap.init();

    QTimer::singleShot(0, &app, [] { QCoreApplication::exit(7); });

    QCOMPARE(bootstrap.run(), 7);
}

void TestBaseBootstrap::organizationCanBeChanged()
{
    auto &app = *qobject_cast<QApplication *>(QCoreApplication::instance());
    BaseBootstrap bootstrap(app, "sender", "Sender", "MIREA");
    bootstrap.init();

    QTimer::singleShot(0, &app, &QCoreApplication::quit);
    bootstrap.run();

    QCOMPARE(QCoreApplication::organizationName(), QString("MIREA"));
}

QTEST_MAIN(TestBaseBootstrap)
#include "tst_base_bootstrap.moc"
