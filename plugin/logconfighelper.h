#pragma once

#include <QObject>

#define JOURNALD_DROPIN_DIR "journald.conf.d"

#ifndef JOURNALD_CONFIG_PATH_RUNTIME
#define JOURNALD_CONFIG_PATH_RUNTIME "/run/systemd/" JOURNALD_DROPIN_DIR
#endif
#ifndef JOURNALD_CONFIG_PATH_SYSTEM
#define JOURNALD_CONFIG_PATH_SYSTEM "/etc/systemd/" JOURNALD_DROPIN_DIR
#endif
#ifndef LOGFILE_SNIPPET_PREFIX
#define LOGFILE_SNIPPET_PREFIX "60"
#endif
#ifndef LOGFILE_SNIPPET
#define LOGFILE_SNIPPET LOGFILE_SNIPPET_PREFIX"-jolla-settings-labs.conf"
#endif

class QQmlEngine;
class QJSEngine;

class LogConfigHelper: public QObject
{
    Q_OBJECT
public:
    explicit LogConfigHelper(QObject *parent = 0);
    virtual ~LogConfigHelper();

    Q_INVOKABLE static QString readFile(bool runtime = true);
    Q_INVOKABLE static bool writeFile(const QString &content, bool runtime = true);

    Q_INVOKABLE static void reloadConfig();
    Q_INVOKABLE static void removeAll();

    // singleton type provider callback
    static QObject* singleton(QQmlEngine *engine, QJSEngine *scriptEngine);
};

