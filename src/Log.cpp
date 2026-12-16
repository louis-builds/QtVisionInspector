#include "Log.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QMutex>
#include <QStandardPaths>

#include <cstdio>

namespace {

constexpr qint64 kMaxSize = 1024 * 1024;

QMutex mutex;
QFile file;

const char *levelName(QtMsgType type) {
    switch (type) {
    case QtDebugMsg: return "DEBUG";
    case QtInfoMsg: return "INFO";
    case QtWarningMsg: return "WARN";
    case QtCriticalMsg: return "ERROR";
    case QtFatalMsg: return "FATAL";
    }
    return "?";
}

void writeMessage(QtMsgType type, const QMessageLogContext &, const QString &text) {
    const QByteArray line = QString("%1 %2 %3\n")
                                .arg(QDateTime::currentDateTime().toString(Qt::ISODateWithMs), levelName(type), text)
                                .toUtf8();
    const QMutexLocker lock(&mutex);  // the UI and worker threads both log
    std::fputs(line.constData(), stderr);
    if (file.isOpen()) {
        file.write(line);
        file.flush();  // keep the last lines if the program crashes
    }
}

}  // namespace

QString initLog() {
    const QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));
    dir.mkpath(".");
    const QString path = dir.filePath("viewer.log");

    // Keep one old file, so logs cannot fill the disk of a machine that runs for months.
    if (QFile(path).size() > kMaxSize) {
        QFile::remove(path + ".1");
        QFile::rename(path, path + ".1");
    }

    file.setFileName(path);
    const bool opened = file.open(QIODevice::WriteOnly | QIODevice::Append);
    qInstallMessageHandler(writeMessage);
    if (!opened)
        qWarning().noquote() << "Cannot write log file:" << path;
    return path;
}
