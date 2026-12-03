/*
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 Jolla Mobile Ltd
 * Copyright (c) 2026 Peter G. (nephros)
*/

import QtQuick 2.6
import Sailfish.Silica 1.0
import Sailfish.Settings.Labs 1.0
import com.jolla.settings.system 1.0
import org.nemomobile.systemsettings 1.0

import Nemo.Configuration 1.0

Page {
    id: root

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: content.height

        Column {
            id: content

            width: page.width - Theme.horizontalPageMargin
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: Theme.paddingMedium

            PageHeader {
                //% "Advanced Date and Time Settings"
                //: section header
                title: qsTrId("settings-sailfish_labs-datetime-he-title")
            }

            ComboBox {
                id: weekDayBox

                //% "Weeks start with"
                //: switch text
                label: qsTrId("settings-sailfish_labs-datetime-box-label")
                //% "Override the system locale's default for first day of the week. Note that this will affect Sailfish OS graphical applications and user interface, but not necessarily other programs."
                //: switch description
                description: qsTrId("settings-sailfish_labs-datetime-box-desc")

                // 0-6, Sun = 0, Sat = 6
                // note that this is unlike Qt, but like JavaScript
                // https://doc.qt.io/archives/qt-5.6/qml-qtqml-locale.html#firstDayOfWeek-prop
                menu: ContextMenu {
                    MenuItem { // Sunday
                        text: Qt.locale().standaloneDayName(0, Locale.LongFormat)
                    }
                    MenuItem { // Monday
                        text: Qt.locale().standaloneDayName(1, Locale.LongFormat)
                    }
                    MenuItem { // Saturday
                        text: Qt.locale().standaloneDayName(6, Locale.LongFormat)
                    }
                }
                Component.onCompleted: getWeekDayConfig()
                onCurrentIndexChanged: updateWeekDayConfig(currentIndex)
            }
        }
    }

    function getWeekDayConfig() {
        var fdow = firstDayOfWeekConfig.value
        if (fdow < 2)
            weekDayBox.currentIndex = fdow
        else if (fdow.value == 6)
            weekDayBox.currentIndex = 2
        else // "Nobody should be suffering from Sunday as the first day of the week :)"
            weekDayBox.currentIndex = 1
    }

    function updateWeekDayConfig(newValue) {
        if (newValue != firstDayOfWeekConfig.value) {
            if (newValue == -1)
                firstDayOfWeekConfig.value = Qt.locale().firstDayOfWeek
            else if (newValue < 2)
                firstDayOfWeekConfig.value = newValue
            else if (newValue == 2)
                firstDayOfWeekConfig.value = 6
        }
    }

    ConfigurationValue {
        id: firstDayOfWeekConfig

        key: "/desktop/sailfish/experimental/l18n/lc_firstdayofweek"
        // FIXME: Should probably go here, parallel to lc_timeformat24h
        //key: "/sailfish/i18n/lc_firstdayofweek"

        defaultValue: Qt.locale().firstDayOfWeek
    }
}
