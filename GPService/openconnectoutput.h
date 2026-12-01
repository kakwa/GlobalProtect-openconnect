#ifndef OPENCONNECTOUTPUT_H
#define OPENCONNECTOUTPUT_H

#include <QtCore/QByteArray>
#include <QtCore/QList>
#include <QtCore/QString>

// A whole line of openconnect output.
struct OutputLine {
    QString text;      // the whole line, trimmed: what Tunnel events are matched on
    QString unlogged;  // the end of the line not logged yet by takePartial(), trimmed
};

// Splits openconnect output, read in chunks of any size, into whole lines. Tunnel
// events must only be matched on whole lines, but a prompt that openconnect prints
// without a newline (and then waits on stdin) must still reach the log: takePartial()
// hands out the unfinished line for logging, and the line is later returned whole
// with only the part not logged yet. No QProcess dependency, so it can be tested alone.
class OpenconnectOutput
{
public:
    // Adds a chunk of output; returns the lines it completes, empty lines left out.
    QList<OutputLine> append(const QByteArray &bytes);

    // The part of the unfinished last line not handed out yet, trimmed; empty if none.
    QString takePartial();

    // Forgets the unfinished line, for a new openconnect process.
    void clear();

private:
    QByteArray pending;    // the unfinished last line
    qsizetype logged = 0;  // how many bytes of pending takePartial() handed out
};

#endif // OPENCONNECTOUTPUT_H
