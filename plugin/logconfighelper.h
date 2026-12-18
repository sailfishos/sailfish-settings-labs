/*
 * Copyright (c) 2026 Peter G. (nephros)
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include <QObject>
#include <QVariantMap>

#ifndef SYSTEMSETTINGS_BUILD_LIBRARY
#ifdef SAILFISH_SETTINGS_LABS
#ifndef SAILFISH_SETTINGS_LABS_WARNIG_SHOWN
#define SAILFISH_SETTINGS_LABS_WARNIG_SHOWN
#warning "This should probably be moved from Labs into org.nemomobile.systemsettings!"
#endif
#endif
#endif

#ifndef JOURNALD_CONFIG_PATH_RUNTIME
#define JOURNALD_CONFIG_PATH_RUNTIME "/run/systemd"
#endif
#ifndef JOURNALD_CONFIG_PATH_SYSTEM
#define JOURNALD_CONFIG_PATH_SYSTEM "/etc/systemd"
#endif
#ifndef JOURNALD_DROPIN_NAME_PREFIX
#define JOURNALD_DROPIN_NAME_PREFIX "60"
#endif
#ifndef JOURNALD_DROPIN_NAME
#define JOURNALD_DROPIN_NAME JOURNALD_DROPIN_NAME_PREFIX"-jolla-settings-labs.conf"
#endif

#define JOURNALD_DROPIN_DIR "journald.conf.d"
#define JOURNALD_DROPIN_PATH_RUNTIME JOURNALD_CONFIG_PATH_RUNTIME "/" JOURNALD_DROPIN_DIR
#define JOURNALD_DROPIN_PATH_SYSTEM  JOURNALD_CONFIG_PATH_SYSTEM "/" JOURNALD_DROPIN_DIR

class QQmlEngine;
class QJSEngine;

class LogConfigHelper: public QObject
{
    Q_OBJECT
    Q_ENUMS(JournalOperation)
public:
    enum JournalOperation {
          Invalid
        , RestartDaemon
        , SyncJournal
        , FlushJournal
        , RotateJournal
        , ReloadJournal
    };

    explicit LogConfigHelper(QObject *parent = 0);
    virtual ~LogConfigHelper();

    Q_INVOKABLE static QVariantMap currentConfig(bool runtime = true);
    //Q_INVOKABLE static QString readFile(bool runtime = true);
    Q_INVOKABLE static bool writeFile(const QString &content, bool runtime = true);

    Q_INVOKABLE static void request(const JournalOperation &op = JournalOperation::Invalid);
    Q_INVOKABLE static void removeAll();

    // singleton type provider callback
    static QObject* singleton(QQmlEngine *engine, QJSEngine *scriptEngine);
};

