TEMPLATE = aux

INSTALLS += entry qml

NAME=datetime

entry.files = $$PWD/entries/labs-$${NAME}.json
entry.path = /usr/share/jolla-settings/entries

qml.files = qml/$${NAME}.qml
qml.path = /usr/share/sailfish-settings-labs/$${NAME}
