#include <QtTest>
#include <QWidget>

// The test links only the QtLibTest library (not Qt::Widgets/Qt::Core/Qt::Test directly),
// so every check below also proves that QtLibTest forwards QtLib
// (Widgets, Core) and the Qt Test module.

class TestQtLibTest : public QObject
{
    Q_OBJECT

private slots:
    void qtMajorVersionMatchesCMake();
    void coreIsAvailable();
    void widgetsAreAvailable();
    void qtTestModuleIsAvailable();
    void cxx17IsEnabled();
};

void TestQtLibTest::qtMajorVersionMatchesCMake()
{
    QCOMPARE(int(QT_VERSION_MAJOR), int(EXPECTED_QT_MAJOR));
}

void TestQtLibTest::coreIsAvailable()
{
    QObject object;
    object.setObjectName("core");
    QCOMPARE(object.objectName(), QString("core"));
}

void TestQtLibTest::widgetsAreAvailable()
{
    QWidget widget;
    widget.setWindowTitle("QtLib");
    QCOMPARE(widget.windowTitle(), QString("QtLib"));
}

void TestQtLibTest::qtTestModuleIsAvailable()
{
    QObject object;
    QSignalSpy spy(&object, &QObject::objectNameChanged);
    object.setObjectName("test");
    QCOMPARE(spy.count(), 1);
}

void TestQtLibTest::cxx17IsEnabled()
{
    QVERIFY(__cplusplus >= 201703L);
}

QTEST_MAIN(TestQtLibTest)
#include "tst_qt_lib_test.moc"
