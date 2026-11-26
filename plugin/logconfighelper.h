#pragma once

#include <QObject>
#include <QtQml>
#include <QQmlEngine>

class LogConfigHelper: public QObject
{
    Q_OBJECT
public:
    explicit LogConfigHelper(QObject *parent = 0);
    virtual ~LogConfigHelper();

    Q_INVOKABLE static void removeAll();
    Q_INVOKABLE static QString readFile(bool runtime = true);
    Q_INVOKABLE static bool writeFile(const QString &content, bool runtime = true);
    Q_INVOKABLE static void reloadConfig();
};

// singleton type provider callback
#if __cplusplus >= 201703L // c++17
[[maybe_unused]]
#endif
static QObject *LogConfigHelper_singletonprovider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(engine)
    Q_UNUSED(scriptEngine)

    LogConfigHelper *helper = new LogConfigHelper();
    return helper;
}


