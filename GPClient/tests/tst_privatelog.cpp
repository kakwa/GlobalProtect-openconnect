// Tests that the client log is private to the user: the log folder is 0700 and every
// log file, the current one and the rotated ones, is 0600. The log holds the user
// name, the Portal and Gateway addresses and the Tunnel details.

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QTemporaryDir>
#include <QtTest/QTest>
#include <plog/Record.h>

#include "privatelog.h"

namespace {

const QFile::Permissions userOnlyDir = QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner
    | QFile::ReadUser | QFile::WriteUser | QFile::ExeUser;
const QFile::Permissions userOnlyFile = QFile::ReadOwner | QFile::WriteOwner
    | QFile::ReadUser | QFile::WriteUser;
const QFile::Permissions readableByAll = QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner
    | QFile::ReadUser | QFile::WriteUser | QFile::ExeUser
    | QFile::ReadGroup | QFile::ExeGroup | QFile::ReadOther | QFile::ExeOther;

} // namespace

class TestPrivateLog : public QObject
{
    Q_OBJECT

private slots:
    void createsFolderForUserOnly()
    {
        QTemporaryDir root;
        const QString dir = root.path() + "/cache/gpclient";

        makeLogDirPrivate(dir);

        QVERIFY(QDir(dir).exists());
        QCOMPARE(QFile::permissions(dir), userOnlyDir);
    }

    // A folder and log files left by an older client were readable by other users.
    void tightensExistingFolderAndLogs()
    {
        QTemporaryDir root;
        const QString dir = root.path() + "/gpclient";
        QVERIFY(QDir().mkpath(dir));
        QVERIFY(QFile::setPermissions(dir, readableByAll));
        for (const QString name : { "gpclient.log", "gpclient.1.log", "gpclient.2.log" }) {
            QFile f(dir + "/" + name);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.close();
            QVERIFY(QFile::setPermissions(f.fileName(), QFile::ReadOwner | QFile::WriteOwner | QFile::ReadGroup | QFile::ReadOther));
        }

        makeLogDirPrivate(dir);

        QCOMPARE(QFile::permissions(dir), userOnlyDir);
        QCOMPARE(QFile::permissions(dir + "/gpclient.log"), userOnlyFile);
        QCOMPARE(QFile::permissions(dir + "/gpclient.1.log"), userOnlyFile);
        QCOMPARE(QFile::permissions(dir + "/gpclient.2.log"), userOnlyFile);
    }

    // plog creates a new current file at each rollover; every file must stay private.
    void logFilesStayPrivateAcrossRollovers()
    {
        QTemporaryDir root;
        const QString dir = root.path() + "/gpclient";
        makeLogDirPrivate(dir);
        PrivateRollingFileAppender appender(dir + "/gpclient.log", 1000, 3);

        for (int i = 0; i < 100; ++i) {
            plog::Record record(plog::info, "test", 1, "tst_privatelog.cpp", nullptr, 0);
            record << "A log line long enough to fill the 1000 byte file in a few writes, number " << i;
            appender.write(record);
        }

        const QStringList files = QDir(dir).entryList({ "gpclient*.log" }, QDir::Files, QDir::Name);
        QCOMPARE(files, QStringList({ "gpclient.1.log", "gpclient.2.log", "gpclient.log" }));
        for (const QString &name : files) {
            QCOMPARE(QFile::permissions(dir + "/" + name), userOnlyFile);
        }
    }
};

QTEST_GUILESS_MAIN(TestPrivateLog)
#include "tst_privatelog.moc"
