#ifndef PROCESSERROR_H
#define PROCESSERROR_H

#include <QtCore/QProcess>

// Whether a QProcess error ends the process without a finished() signal to follow.
// Only a process that failed to start does: a crash is followed by finished(), and
// the other errors leave the process running. The service reports a disconnect on
// finished() and on these errors, so exactly once per openconnect process.
bool errorEndsProcess(QProcess::ProcessError error);

#endif // PROCESSERROR_H
