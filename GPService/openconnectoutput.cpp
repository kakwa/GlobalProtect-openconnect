#include "openconnectoutput.h"

QList<OutputLine> OpenconnectOutput::append(const QByteArray &bytes)
{
    pending += bytes;

    QList<OutputLine> lines;
    qsizetype end;
    while ((end = pending.indexOf('\n')) >= 0) {
        const QByteArray line = pending.left(end);
        const QString text = QString::fromLocal8Bit(line).trimmed();
        if (!text.isEmpty()) {
            lines.append({ text, QString::fromLocal8Bit(line.mid(logged)).trimmed() });
        }
        pending.remove(0, end + 1);
        logged = 0;
    }
    return lines;
}

QString OpenconnectOutput::takePartial()
{
    const QString part = QString::fromLocal8Bit(pending.mid(logged)).trimmed();
    logged = pending.size();
    return part;
}

void OpenconnectOutput::clear()
{
    pending.clear();
    logged = 0;
}
