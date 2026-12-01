#include <QtCore/QDir>
#include <QtCore/QFile>
#include <sys/stat.h>

#include "privatelog.h"

void makeLogDirPrivate(const QString &dir)
{
    QDir().mkpath(dir);
    QFile::setPermissions(dir, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);

    const QFileInfoList logs = QDir(dir).entryInfoList({ "*.log" }, QDir::Files);
    for (const QFileInfo &log : logs) {
        QFile::setPermissions(log.filePath(), QFile::ReadOwner | QFile::WriteOwner);
    }
}

PrivateRollingFileAppender::PrivateRollingFileAppender(const QString &fileName, size_t maxFileSize, int maxFiles)
    : fileName(fileName.toLocal8Bit())
    , appender(this->fileName.constData(), maxFileSize, maxFiles)
{
}

// plog gives no hook for the moment it creates a file, so the current file is made
// private after every write: one cheap system call per log line.
void PrivateRollingFileAppender::write(const plog::Record &record)
{
    appender.write(record);
    ::chmod(fileName.constData(), S_IRUSR | S_IWUSR);
}
