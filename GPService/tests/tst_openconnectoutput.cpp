// Tests for the buffer that turns openconnect output, read in arbitrary chunks, into
// whole lines to match and text to log. A prompt without a trailing newline must
// reach the log while openconnect waits, and no text may be logged twice or lost.

#include <QtTest/QTest>

#include "openconnectoutput.h"

class TestOpenconnectOutput : public QObject
{
    Q_OBJECT

private slots:
    void wholeLineInOneRead()
    {
        OpenconnectOutput output;

        const QList<OutputLine> lines = output.append("Connected to 203.0.113.10:443\n");

        QCOMPARE(lines.size(), 1);
        QCOMPARE(lines.at(0).text, QString("Connected to 203.0.113.10:443"));
        QCOMPARE(lines.at(0).unlogged, QString("Connected to 203.0.113.10:443"));
        QCOMPARE(output.takePartial(), QString());
    }

    void severalLinesInOneRead()
    {
        OpenconnectOutput output;

        const QList<OutputLine> lines = output.append("first\r\n\nsecond\nthi");

        QCOMPARE(lines.size(), 2);
        QCOMPARE(lines.at(0).text, QString("first"));
        QCOMPARE(lines.at(1).text, QString("second"));
        QCOMPARE(output.takePartial(), QString("thi"));
    }

    // A line split across reads is matched whole once its end arrives.
    void lineSplitAcrossReads()
    {
        OpenconnectOutput output;

        QVERIFY(output.append("Configured as 10.0.").isEmpty());
        const QList<OutputLine> lines = output.append("0.2, with SSL connected\n");

        QCOMPARE(lines.size(), 1);
        QCOMPARE(lines.at(0).text, QString("Configured as 10.0.0.2, with SSL connected"));
        QCOMPARE(lines.at(0).unlogged, QString("Configured as 10.0.0.2, with SSL connected"));
    }

    // openconnect prints its certificate prompt without a newline and waits on stdin.
    void promptWithoutNewlineIsLoggedOnce()
    {
        OpenconnectOutput output;
        const QByteArray prompt = "Enter 'yes' to accept, 'no' to abort; anything else to view: ";

        QVERIFY(output.append(prompt).isEmpty());
        QCOMPARE(output.takePartial(), QString("Enter 'yes' to accept, 'no' to abort; anything else to view:"));
        QCOMPARE(output.takePartial(), QString());

        const QList<OutputLine> lines = output.append("\n");
        QCOMPARE(lines.size(), 1);
        QCOMPARE(lines.at(0).text, QString("Enter 'yes' to accept, 'no' to abort; anything else to view:"));
        QCOMPARE(lines.at(0).unlogged, QString());
    }

    // The part already logged is not logged again; the rest is, and the line is matched whole.
    void restOfPartlyLoggedLine()
    {
        OpenconnectOutput output;

        output.append("Configured as 10.0.");
        QCOMPARE(output.takePartial(), QString("Configured as 10.0."));
        output.append("0.2, with SSL ");
        QCOMPARE(output.takePartial(), QString("0.2, with SSL"));
        const QList<OutputLine> lines = output.append("connected\nnext");

        QCOMPARE(lines.size(), 1);
        QCOMPARE(lines.at(0).text, QString("Configured as 10.0.0.2, with SSL connected"));
        QCOMPARE(lines.at(0).unlogged, QString("connected"));
        QCOMPARE(output.takePartial(), QString("next"));
    }

    void clearDropsTheUnfinishedLine()
    {
        OpenconnectOutput output;

        output.append("half a line");
        output.clear();

        QCOMPARE(output.takePartial(), QString());
        const QList<OutputLine> lines = output.append("new line\n");
        QCOMPARE(lines.size(), 1);
        QCOMPARE(lines.at(0).text, QString("new line"));
    }
};

QTEST_APPLESS_MAIN(TestOpenconnectOutput)
#include "tst_openconnectoutput.moc"
