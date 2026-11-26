
#include "logconfighelper.h"

#include <QDir>
#include <QSaveFile>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCall>

#include <QDebug>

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

LogConfigHelper::LogConfigHelper(QObject *parent) : QObject(parent)
{
    Q_UNUSED(parent);
};

LogConfigHelper::~LogConfigHelper() {};

void LogConfigHelper::removeAll()
{
    QFile rfile(getPath(true)  + QDir::separator() + QString::fromLocal8Bit(LOGFILE_SNIPPET));
    QFile sfile(getPath(false) + QDir::separator() + QString::fromLocal8Bit(LOGFILE_SNIPPET));
    rfile.remove();
    sfile.remove();

    // remove dirs if empty:
    QDir().rmpath(getPath(true));
    QDir().rmpath(getPath(false));
}

QString LogConfigHelper::readFile(bool runtime)
{
    QFile file(getPath(runtime) + QDir::separator() + QString::fromLocal8Bit(LOGFILE_SNIPPET));
    file.open(QIODevice::ReadOnly);
    if(file.isOpen())
        return QString::fromLocal8Bit(file.readAll());
    return QString();
};


bool LogConfigHelper::writeFile(const QString &content, bool runtime)
{

    QString path = getPath(runtime);
    QDir dir;
    QSaveFile file(path + QDir::separator() + QString::fromLocal8Bit(LOGFILE_SNIPPET));
    // ensure the location exists:
    if (!dir.exists(path)) {
        dir.mkpath(path);
    }

    file.open(QIODevice::WriteOnly);

    if (!file.isOpen()) {
            qWarning() << "Could not open file!";
            return false;
    }
    QTextStream stream(&file);
    stream << content;
    stream.flush();

    return file.commit();
};

void LogConfigHelper::reloadConfig()
{
    /*
    QDBusInterface dbus(QStringLiteral("org.freedesktop.systemd1"),
                        QStringLiteral("/org/freedesktop/systemd1/unit/systemd_2djournald_2eservice"),
                        QStringLiteral("org.freedesktop.systemd1.Service"),
                         QDBusConnection::systemBus()
                    );
    (void) dbus.asyncCall(QStringLiteral("Restart"), QVariant::fromValue(QStringLiteral("replace")));
    */

    QDBusMessage message = QDBusMessage::createMethodCall(
                            QStringLiteral("org.freedesktop.systemd1"),
                            QStringLiteral("/org/freedesktop/systemd1/unit/systemd_2djournald_2eservice"),
                            QStringLiteral("org.freedesktop.systemd1.Service"),
                            QStringLiteral("Restart"));
    message.setArguments( {QVariant::fromValue(QStringLiteral("replace")) });
    QDBusConnection::systemBus().asyncCall(message);
};
