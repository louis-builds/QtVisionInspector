#pragma once
#include <QString>

// Sends qInfo(), qWarning() etc. to a log file as well as the terminal. Safe to use from any thread.
// Call once, after QApplication exists and its name is set. Returns the log file path.
QString initLog();
