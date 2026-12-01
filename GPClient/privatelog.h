#ifndef PRIVATELOG_H
#define PRIVATELOG_H

#include <QtCore/QByteArray>
#include <QtCore/QString>
#include <plog/Appenders/IAppender.h>
#include <plog/Appenders/RollingFileAppender.h>
#include <plog/Formatters/TxtFormatter.h>

// The client log holds the user name, the Portal and Gateway addresses and the Tunnel
// details, so only the user may read it.

// Creates the log folder if needed and makes it 0700, and the log files already in
// it 0600, so a folder or log left by an older client is tightened too.
void makeLogDirPrivate(const QString &dir);

// plog's rotating file log, whose files are 0600. plog creates each new current file
// readable by all (minus the umask), at the first write and at every rollover; the
// rotated files are renamed current files, so they keep its mode.
class PrivateRollingFileAppender : public plog::IAppender
{
public:
    PrivateRollingFileAppender(const QString &fileName, size_t maxFileSize, int maxFiles);

    void write(const plog::Record &record) override;

private:
    QByteArray fileName;
    plog::RollingFileAppender<plog::TxtFormatter> appender;
};

#endif // PRIVATELOG_H
