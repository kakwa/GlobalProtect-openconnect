#include "processerror.h"

bool errorEndsProcess(QProcess::ProcessError error)
{
    return error == QProcess::FailedToStart;
}
