// Tests that the service reports exactly one disconnect per openconnect process.
// GPService emits disconnected() on QProcess::finished and on the errors for which
// errorEndsProcess() is true; these tests run real processes to check that the two
// together fire once, both for a crash and for a process that never starts.

#include <QtCore/QProcess>
#include <QtTest/QSignalSpy>
#include <QtTest/QTest>

#include "processerror.h"

namespace {

// Counts the disconnects GPService would report for a process, the way it wires them.
class DisconnectCounter
{
public:
    explicit DisconnectCounter(QProcess *process)
    {
        QObject::connect(process, &QProcess::errorOccurred, [this](QProcess::ProcessError error) {
            if (errorEndsProcess(error)) {
                ++count;
            }
        });
        QObject::connect(process, &QProcess::finished, [this]() { ++count; });
    }

    int count = 0;
};

} // namespace

class TestProcessError : public QObject
{
    Q_OBJECT

private slots:
    void crashedProcessDisconnectsOnce()
    {
        QProcess process;
        DisconnectCounter disconnects(&process);
        QSignalSpy errors(&process, &QProcess::errorOccurred);

        process.start("sh", { "-c", "kill -9 $$" });
        QVERIFY(process.waitForFinished(5000));
        QTest::qWait(100);

        QCOMPARE(errors.count(), 1);
        QCOMPARE(errors.at(0).at(0).value<QProcess::ProcessError>(), QProcess::Crashed);
        QCOMPARE(disconnects.count, 1);
    }

    void processThatFailsToStartDisconnectsOnce()
    {
        QProcess process;
        DisconnectCounter disconnects(&process);
        QSignalSpy errors(&process, &QProcess::errorOccurred);

        process.start("/nonexistent/openconnect", {});
        QVERIFY(errors.count() > 0 || errors.wait(5000));
        QTest::qWait(100);

        QCOMPARE(errors.count(), 1);
        QCOMPARE(errors.at(0).at(0).value<QProcess::ProcessError>(), QProcess::FailedToStart);
        QCOMPARE(disconnects.count, 1);
    }

    // These errors leave the process running: no disconnect.
    void errorsOfARunningProcessDoNotDisconnect()
    {
        QVERIFY(!errorEndsProcess(QProcess::Timedout));
        QVERIFY(!errorEndsProcess(QProcess::ReadError));
        QVERIFY(!errorEndsProcess(QProcess::WriteError));
        QVERIFY(!errorEndsProcess(QProcess::UnknownError));
    }
};

QTEST_GUILESS_MAIN(TestProcessError)
#include "tst_processerror.moc"
