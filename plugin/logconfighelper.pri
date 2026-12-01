# configures the log config helper classes

QT += dbus

CONFIG += link_pkgconfig
PKGCONFIG += packagekitqt5

LIBS += -lrpmbuild

SOURCES += \
    logconfighelper.cpp \
    rpmtool.cpp
HEADERS += \
    logconfighelper.h \
    rpmtool.h

# optionally override builtins here:
# JOURNALD_CONFIG_PATH_RUNTIME = "/run/systemd"
# JOURNALD_CONFIG_PATH_SYSTEM = "/etc/systemd"
# JOURNALD_DROPIN_NAME_PREFIX = "60"
# JOURNALD_DROPIN_NAME = "$${JOURNALD_DROPIN_NAME_PREFIX}-jolla-settings-labs.conf"

# DEFINES += JOURNALD_CONFIG_PATH_RUNTIME=\\\"$${JOURNALD_CONFIG_PATH_RUNTIME}\\\"
# DEFINES += JOURNALD_CONFIG_PATH_SYSTEM=\\\"$${JOURNALD_CONFIG_PATH_SYSTEM}\\\"
# DEFINES += JOURNALD_DROPIN_NAME_PREFIX=\\\"$${JOURNALD_DROPIN_NAME_PREFIX}\\\"
# DEFINES += JOURNALD_DROPIN_NAME=\\\"$${JOURNALD_DROPIN_NAME}\\\"
