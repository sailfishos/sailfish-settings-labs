TEMPLATE = aux

INSTALLS += entry qml

TARGET = home

entry.files = $$PWD/entries/labs-$${TARGET}.json
entry.path = /usr/share/jolla-settings/entries

qml.files = qml/home.qml
qml.path = /usr/share/sailfish-settings-labs/$${TARGET}
