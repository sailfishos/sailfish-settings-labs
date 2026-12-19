/*
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 Jolla Mobile Ltd
 */

import QtQuick 2.6
import Sailfish.Silica 1.0
import Sailfish.Settings.Labs 1.0
import Nemo.Configuration 1.0

Page {
    ConfigurationValue {
        id: showCoverIcons

        key: "/desktop/sailfish/experimental/show_cover_icons"
        defaultValue: false
    }

    ConfigurationValue {
        id: compactCovers

        key: "/desktop/sailfish/experimental/compact_covers"
        defaultValue: false
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column

            width: parent.width

            PageHeader {
                //% "Home"
                title: qsTrId("settings-sailfish-labs-home-page")
                //% "Settings Labs"
                description: qsTrId("settings-sailfish-labs-name")
            }

            TextSwitch {
                //% "Show app icons on covers"
                text: qsTrId("settings-sailfish-labs-home-show-cover-icons")
                //% "The app icon appears in the top left corner of the cover when you minimise an app."
                description: qsTrId("settings-sailfish-labs-home-show-cover-icons-description")
                automaticCheck: false
                checked: showCoverIcons.value
                onClicked: showCoverIcons.value = !checked
            }

            TextSwitch {
                //% "Compact covers"
                text: qsTrId("settings-sailfish-labs-home-compact-covers")
                //% "Fit a third row of covers in the two-column view on devices with taller screens."
                description: qsTrId("settings-sailfish-labs-home-compact-covers-description")
                automaticCheck: false
                checked: compactCovers.value
                onClicked: compactCovers.value = !checked
            }
        }

        VerticalScrollDecorator {}
    }
}
