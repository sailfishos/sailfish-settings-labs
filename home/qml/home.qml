/*
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 Jolla Mobile Ltd
 * Copyright (c) 2026 Peter G. (nephros)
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
        id: xdgWindowRotation

        key: "/desktop/lipstick-jolla-home/xdg_window_rotation"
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

            SectionHeader {
                //% "Wayland Compositor"
                text: qsTrId("settings-sailfish_labs-home-page-sh-compositor-title")
            }

            /* For applications using xdg-shell instead of wl_shell with wayland */
            TextSwitch {
                width: parent.width
                //% "Let application rotation follow device orientation"
                text: qsTrId("settings-sailfish_labs-home-xdgrotation-sw-text")
                //% "Allow applications to rotate their output windows according to orientation of the device. This mainly applies to apps using third-party frameworks (like some games)."
                description: qsTrId("settings-sailfish_labs-home-xdgrotation-sw-desc")
                automaticCheck: false
                checked: xdgWindowRotation.value
                onClicked: xdgWindowRotation.value = !xdgWindowRotation.value
            }
        }

        VerticalScrollDecorator {}
    }
}
