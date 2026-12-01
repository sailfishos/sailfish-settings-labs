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

#include <QDebug>

static const QString JOURNALD_DBUS_SERVICE = QStringLiteral("org.freedesktop.systemd1");
static const QString JOURNALD_DBUS_PATH    = QStringLiteral("/org/freedesktop/systemd1/unit/systemd_2djournald_2eservice");
static const QString JOURNALD_DBUS_IFACE   = QStringLiteral("org.freedesktop.systemd1.Service");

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
    return QString(runtime ? JOURNALD_CONFIG_PATH_RUNTIME : JOURNALD_CONFIG_PATH_SYSTEM);
};

/*
 * class LogConfigHelper
 */
LogConfigHelper::LogConfigHelper(QObject *parent) : QObject(parent)
{
    Q_UNUSED(parent);
};

LogConfigHelper::~LogConfigHelper() {};

void LogConfigHelper::removeAll()
{
    QFile rfile(getPath(true)  + QDir::separator() + QString::fromLocal8Bit(JOURNALD_DROPIN_NAME));
    QFile sfile(getPath(false) + QDir::separator() + QString::fromLocal8Bit(JOURNALD_DROPIN_NAME));
    rfile.remove();
    sfile.remove();

    // remove dirs if empty:
    QDir().rmpath(getPath(true));
    QDir().rmpath(getPath(false));
}

QString LogConfigHelper::readFile(bool runtime)
{
    QFile file(getPath(runtime) + QDir::separator() + QString::fromLocal8Bit(JOURNALD_DROPIN_NAME));
    file.open(QIODevice::ReadOnly);
    if(file.isOpen())
        return QString::fromLocal8Bit(file.readAll());
    return QString();
};


bool LogConfigHelper::writeFile(const QString &content, bool runtime)
{

    QString path = getPath(runtime);
    QDir dir;
    QSaveFile file(path + QDir::separator() + QString::fromLocal8Bit(JOURNALD_DROPIN_NAME));

    // ensure the location exists:
    if (!dir.exists(path)) {
        dir.mkpath(path);
    }

    file.open(QIODevice::WriteOnly);

    if (!file.isOpen()) {
            qWarning() << "Could not open file:" << file.errorString();
            return false;
    }
    QTextStream stream(&file);
    stream << content;
    stream.flush();

    return file.commit();
};

#include <signal.h>
void LogConfigHelper::request(const JournalOperation &op)
{
    QDBusMessage message;

    if ( op == JournalOperation::Invalid)
        return;

    int signal = (int) op;

    if ( op == JournalOperation::JournalSync)
        signal = SIGRTMIN+1;

    /*
     * TODO: for journald reconfiguration, is SIGHUP equivalent to RestartUnit??
     *
    if ( op == JournalOperation::RestartDaemon) {
        message = QDBusMessage::createMethodCall(
                        JOURNALD_DBUS_SERVICE,
                        JOURNALD_DBUS_PATH,
                        JOURNALD_DBUS_IFACE,
                        QStringLiteral("Restart"));
        message.setArguments( {
                        QVariant::fromValue(QStringLiteral("replace")),
                        });
        QDBusConnection::systemBus().asyncCall(message);
        return;
    }
    */

    message = QDBusMessage::createMethodCall(
                    JOURNALD_DBUS_SERVICE,
                    JOURNALD_DBUS_PATH,
                    JOURNALD_DBUS_IFACE,
                    QStringLiteral("Kill"));
    message.setArguments( {
                    QVariant::fromValue(QStringLiteral("main")),
                    QVariant::fromValue(signal)
                    });

    QDBusConnection::systemBus().asyncCall(message);
}
