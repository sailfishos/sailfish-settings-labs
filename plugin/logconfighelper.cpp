/*
 * Copyright (c) 2026 Peter G. (nephros)
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "logconfighelper.h"

#include <QDir>
#include <QSaveFile>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCall>

#include <QSettings>
#include <QVariantMap>

#include <QDebug>

#include <signal.h>

static const QString JOURNALD_DBUS_SERVICE = QStringLiteral("org.freedesktop.systemd1");
static const QString JOURNALD_DBUS_PATH    = QStringLiteral("/org/freedesktop/systemd1/unit/systemd_2djournald_2eservice");
static const QString JOURNALD_DBUS_IFACE   = QStringLiteral("org.freedesktop.systemd1.Unit");

static LogConfigHelper *_instance = nullptr;

QObject* LogConfigHelper::singleton(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(engine)
    Q_UNUSED(scriptEngine)

    if (_instance == nullptr) {
        _instance = new LogConfigHelper();
    }
    return _instance;
}

static inline QString getPath(bool runtime = true)
{
    return QString(runtime ? JOURNALD_DROPIN_PATH_RUNTIME : JOURNALD_DROPIN_PATH_SYSTEM);
};

static QString getFilePath(bool runtime = true)
{
    return getPath(runtime) + QDir::separator() + QString::fromLocal8Bit(JOURNALD_DROPIN_NAME);
};


/*
 * class LogConfigHelper
 */
LogConfigHelper::LogConfigHelper(QObject *parent) : QObject(parent)
{
    Q_UNUSED(parent);
    qWarning() << Q_FUNC_INFO << "This should probably be moved from Labs into org.nemomobile.systemsettings!";
};

LogConfigHelper::~LogConfigHelper() {};

void LogConfigHelper::removeAll()
{
    QFile rfile(getFilePath(true));
    QFile sfile(getFilePath(false));
    rfile.remove();
    sfile.remove();

    // remove dirs if empty:
    QDir().rmpath(getPath(true));
    QDir().rmpath(getPath(false));
}

QVariantMap LogConfigHelper::currentConfig(bool runtime)
{
    QVariantMap journalValues;

    QSettings settings(getFilePath(runtime), QSettings::IniFormat);
    qDebug() << Q_FUNC_INFO << settings.fileName();

    if (!settings.childGroups().contains(QStringLiteral("Journal"))) {
        qDebug() << Q_FUNC_INFO << "Journal group not found in file!";
        return journalValues;
    }

    settings.beginGroup("Journal");
    for (const QString &key : settings.childKeys()) {
        const QString value = settings.value(key).toString().trimmed().toLower();
        // handle systemd's variants for a boolean:
        if (value == "1" || value == "yes" || value == "true" || value == "on")
            journalValues.insert(key, "true");
        else if (value == "0" || value == "no" || value == "false" || value == "off")
            journalValues.insert(key, "false");
        else
            journalValues.insert(key, value);
    }
    settings.endGroup();
    if (journalValues.count() == 0)
        qDebug() << Q_FUNC_INFO << "No settings found in file!";
    return journalValues;
}

/*
QString LogConfigHelper::readFile(bool runtime)
{
    QFile file(getFilePath(runtime));
    file.open(QIODevice::ReadOnly);
    if(file.isOpen())
        return QString::fromLocal8Bit(file.readAll());
    return QString();
};
*/


bool LogConfigHelper::writeFile(const QString &content, bool runtime)
{

    //QString path = getPath(runtime);
    //QSaveFile file(getFile(runtime).fileName());
    QString path = QDir::tempPath();
    QSaveFile file(path + QDir::separator() + QString::fromLocal8Bit(JOURNALD_DROPIN_NAME));

    // ensure the location exists:
    QDir dir;
    if (!dir.exists(path)) {
        dir.mkpath(path);
    }

    file.open(QIODevice::WriteOnly);

    if (!file.isOpen()) {
        qWarning() << "LCH: Could not open file:" << file.errorString();
        return false;
    }
    if (!file.write(content.toUtf8().constData())) {
        qWarning() << "LCH: Could not write to file:" << file.errorString();
        return false;
    }

    bool ok = file.commit();
    return ok;
};

void LogConfigHelper::request(const JournalOperation &op)
{
    if ( op == JournalOperation::Invalid)
        return;

    QDBusMessage message;

    if ( op == JournalOperation::RestartDaemon) {
        message = QDBusMessage::createMethodCall(
                        JOURNALD_DBUS_SERVICE,
                        JOURNALD_DBUS_PATH,
                        JOURNALD_DBUS_IFACE,
                        QStringLiteral("Restart"));
        message.setArguments( {
                        QVariant::fromValue(QStringLiteral("replace")),
                        });
        qDebug() << "LCH: Restarting journald";
        QDBusConnection::systemBus().asyncCall(message);
        return;
    }

    int signal;

    if ( op == JournalOperation::SyncJournal)
        signal = SIGRTMIN+1;
    else if (op == JournalOperation::FlushJournal)
        signal = SIGUSR1;
    else if (op == JournalOperation::RotateJournal)
        signal = SIGUSR2;
    else if (op == JournalOperation::ReloadJournal)
        signal = SIGHUP;
    else {
        qWarning() << "LCH: Bug: operation value not handled!";
        return;
    }

    message = QDBusMessage::createMethodCall(
                    JOURNALD_DBUS_SERVICE,
                    JOURNALD_DBUS_PATH,
                    JOURNALD_DBUS_IFACE,
                    QStringLiteral("Kill"));
    message.setArguments( {
                    QVariant::fromValue(QStringLiteral("main")),
                    QVariant::fromValue(signal)
                    });

    qDebug() << "LCH: Sending signal to journald";
    QDBusConnection::systemBus().asyncCall(message);
}
