/*
 * Copyright (c) 2026 Peter G. (nephros)
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "logconfighelper.h"
#include "rpmtool.h"

#include <QDir>
#include <QSaveFile>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCall>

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
    return QString(runtime ? JOURNALD_CONFIG_PATH_RUNTIME : JOURNALD_CONFIG_PATH_SYSTEM);
};

static QFile getFile(bool runtime = true)
{
    return(getPath(runtime) + QDir::separator() + QString::fromLocal8Bit(JOURNALD_DROPIN_NAME));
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
    QFile rfile = getFile(true);
    QFile sfile = getFile(false);
    rfile.remove();
    sfile.remove();

    // remove dirs if empty:
    QDir().rmpath(getPath(true));
    QDir().rmpath(getPath(false));
}

QString LogConfigHelper::readFile(bool runtime)
{
    QFile file = getFile(runtime);
    file.open(QIODevice::ReadOnly);
    if(file.isOpen())
        return QString::fromLocal8Bit(file.readAll());
    return QString();
};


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
    if(ok && !runtime)
        ok = RpmTool::createLogConfigPackage(file.fileName());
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
