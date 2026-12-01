/*
 * Copyright (c) 2026 Peter G. (nephros)
 * SPDX-License-Identifier: BSD-3-Clause
 */


import QtQuick 2.1
import Sailfish.Silica 1.0
import Sailfish.Settings.Labs 1.0

ComboBox {

    //% "Log Level"
    label: qsTrId("settings-sailfish_labs-journal-box-level-label")

    menu: ContextMenu {
        MenuItem {
            //% "Emergency"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-emerg")
            //% "System is unusable"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-emerg-desc")
        }
        MenuItem {
            //% "Alert"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-alert")
            //% "Action must be taken immediately"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-alert-desc")
        }
        MenuItem {
            //% "Critical"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-crit")
            //% "Critical conditions"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-crit-desc")
        }
        MenuItem {
            //% "Error"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-err")
            //% "Error conditions"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-err-desc")
        }
        MenuItem {
            //% "Warning"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-warn")
            //% "Warning conditions"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-warn-desc")
        }
        MenuItem {
            //% "Notice"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-notice")
            //% "Normal but significant conditions"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-notice-desc")
        }
        MenuItem {
            //% "Informational"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-info")
            //% "Informational messages"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-info-desc")
        }
        MenuItem {
            //% "Debug"
            //: log level menu entry
            text: qsTrId("settings-sailfish_labs-journal-menu-level-debug")
            //% "Debug-level messages"
            property string description: qsTrId("settings-sailfish_labs-journal-menu-level-debug-desc")
        }
    }
}
