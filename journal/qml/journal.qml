/*
 * Copyright (c) 2026 Peter G. (nephros)
 * SPDX-License-Identifier: BSD-3-Clause
 */


import QtQuick 2.1
import Sailfish.Silica 1.0
import Sailfish.Settings.Labs 1.0
import org.nemomobile.systemsettings 1.0 // developer mode setting

import "components"

Page {
    id: root

    property bool runtime: true
    property bool needsServiceRestart: false

    onRuntimeChanged:
        loadCurrentSettings()

    Component.onCompleted: {
        loadCurrentSettings()
    }

    function loadCurrentSettings() {
        var content = LogConfigHelper.currentConfig(runtime)
        console.debug("Read current settings:", JSON.stringify(content))
        levelBox.currentIndex = !!content["MaxLevelStore"]
            ? valueConfig.levels.indexOf(content["MaxLevelStore"])
            : valueConfig.levelDefault
        persistSwitch.checked = (!!content["Storage"] && content["Storage"] == "persistent")
        if (!!content["ReadKMsg"]) {
            switch (content["ReadKMsg"]) { // various systemd "bool" values:
                case "1":
                case "yes":
                case "true":
                case "on":
                    kmsgSwitch.checked = true
                    break
                case "0":
                case "no":
                case "false":
                case "off":
                    kmsgSwitch.checked = false
                    break
                default:
                    kmsgSwitch.checked = true
            }
        }
        if (!!content["RuntimeMaxUse"]) {
            const num = Number(content["RuntimeMaxUse"].slice(0, -1))
            vSizeBox.currentIndex = valueConfig.smallSizes.indexOf(num)
        }
        if (!!content["SystemMaxUse"]) {
            const num = Number(content["SystemMaxUse"].slice(0, -1))
            pSizeBox.currentIndex = valueConfig.largeSizes.indexOf(num)
        }
    }
    function applyAndRestartJournal() {
        prepareContent(true)
    }

    function applyAndReboot() {
        prepareContent(false)
    }

    function restartJournalD() {
        //LogConfigHelper.reloadConfig()
        LogConfigHelper.request(LogConfigHelper.ReloadJournal)
    }

    function resetToDefault() {
        LogConfigHelper.removeAll()
        restartJournalD()
    }

    function prepareContent(restart) {
        var fileContent = [ ]

        if ( (levelBox.currentIndex != -1) && (levelBox.currentIndex != valueConfig.levelDefault) )
            fileContent.push("MaxLevelStore=%1".arg(valueConfig.levels[levelBox.currentIndex]))

        if (!kmsgSwitch.checked)
            fileContent.push("ReadKMsg=no")

        if (persistSwitch.checked) {
            fileContent.push("Storage=persistent")
            if ( pSizeBox.currentIndex != -1)
                fileContent.push("SystemMaxUse=%1M".arg(pSizeBox.configValue))
        } else {
            if ( vSizeBox.currentIndex != -1)
                fileContent.push("RuntimeMaxUse=%1M".arg(vSizeBox.configValue))
        }

        if (fileContent.length > 0) {
            const payload = [  "### This file has been created by Jolla Settings Labs.",
                               "### Please do not edit, create a custom config dropin instead.",
                               "[Journal]",
                               "# >> Jolla Settings",
                               fileContent.join("\n"),
                               "# << Jolla Settings\n",
                           ].join("\n")
            console.debug("Created file payload:\n---\n", payload,  "\n---")


            writeConfigFile(payload, restart)
        }
    }

    function writeConfigFile(payload, restart) {
        LogConfigHelper.writeFile(payload, runtime)
        if (restart) restartJournalD();
    }

    QtObject {
        id: valueConfig
        readonly property var levels: [ "emerg", "alert", "crit", "err", "warning", "notice", "info", "debug" ]
        readonly property int levelDefault: 7 // "debug"
        readonly property var smallSizes: [ 1, 3, 5, 15, 50, 100 ]
        readonly property int smallSizeDefault: 0 // index!
        readonly property var largeSizes: [ 5, 10, 50, 120, 250, 500, 4000 ]
        readonly property int largeSizeDefault: 2 // index!, "50"

        readonly property int sendToNetPort: 4444
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        PullDownMenu {
            MenuItem {
                //% "Reset to default"
                //: menu entry
                text: qsTrId("settings-sailfish_labs-journal-menu-reset")
                onDelayedClick: Remorse.popupAction(
                    root,
                    //% "Resetting all to default"
                    //: remorse popup message
                    qsTrId("settings-sailfish_labs-journal-menu-reset-remorse"),
                    function() { root.resetToDefault() }
                )
            }
            MenuItem {
                visible: runtime
                //% "Apply and restart Log"
                //: menu entry
                text: qsTrId("settings-sailfish_labs-journal-menu-apply-restart")
                onDelayedClick: Remorse.popupAction(
                    root,
                    //% "Applying"
                    //: remorse popup message
                    //~ Apply and restart daemon
                    qsTrId("settings-sailfish_labs-journal-menu-apply-remorse"),
                    function() { root.applyAndRestartJournal() }
                )
            }
            MenuItem {
                visible: !runtime
                //% "Apply and Reboot"
                //: menu entry
                text: qsTrId("settings-sailfish_labs-journal-menu-apply-reboot")
                onDelayedClick: Remorse.popupAction(
                    root,
                    //% "Applying"
                    //: remorse popup message
                    //~ Apply and reboot
                    qsTrId("settings-sailfish_labs-journal-menu-apply-remorse"),
                    function() { applyAndRebootAnimation.start() }
                )
            }
        }
        Column {
            id: column

            width: page.width - Theme.horizontalPageMargin
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: Theme.paddingMedium

            PageHeader {
                //% "Logging"
                //: section header
                title: qsTrId("settings-sailfish_labs-journal-page-adv-section-quicksw")
            }

            Label {
                width: parent.width
                wrapMode: Text.Wrap
                color: Theme.secondaryHighlightColor
                font.pixelSize: Theme.fontSizeSmall
                //% "Use the controls below to change certain aspects of the system logging behavior. The logging service needs to be restarted after changing any of these settings"
                text: qsTrId("settings-sailfish_labs-journal-desc-label")
            }

            ComboBox {
                currentIndex: runtime ? 0 : 1
                onCurrentIndexChanged: runtime = (currentIndex == 0)
                //% "Scope"
                label: qsTrId("settings-sailfish_labs-journal-box-runtime")
                description: runtime
                    //% "Settings will be discarded on reboot"
                    ? qsTrId("settings-sailfish_labs-journal-sw-runtime-desc")
                    //% "Settings will be applied permanently"
                    : qsTrId("settings-sailfish_labs-journal-sw-runtime-persist-desc")
                menu: ContextMenu {
                    MenuItem {
                        //% "Session"
                        text: qsTrId("settings-sailfish_labs-journal-box-menu-runtime")
                    }
                    MenuItem {
                        //% "System"
                        text: qsTrId("settings-sailfish_labs-journal-box-menu-runtime-persist")
                    }
                }
            }

            Separator {
                width: parent.width
                color: Theme.secondaryHighlightColor
            }

            LogLevelBox {
                id: levelBox
                currentIndex: valueConfig.levels[valueConfig.levelDefault]
                //% "The maxium severity of messages to show in the log"
                description: qsTrId("settings-sailfish_labs-journal-box-level-desc")
                //             + ( currentItem.description ? ": " + currentItem.description : "" )
            }

            ComboBox {
                id: vSizeBox

                property int configValue: -1
                enabled: !persistSwitch.checked
                //% "Maximum size"
                label: qsTrId("settings-sailfish_labs-journal-box-size-v-label")
                //% "Maximum log size when “%1” is not enabled"
                //: %1 is the content of settings-sailfish_labs-journal-sw-persist, e.g. 'Keep logs on disk'
                description: qsTrId("settings-sailfish_labs-journal-sw-box-size-v-desc").arg(qsTrId("settings-sailfish_labs-journal-sw-persist"))
                onValueChanged: {
                    configValue = valueConfig.smallSizes[currentIndex]
                }
                menu: ContextMenu {
                    Repeater {
                        model: valueConfig.smallSizes
                        delegate: MenuItem {
                            //% "%Ln Megabyte(s)"
                            text: qsTrId("settings-sailfish_labs-journal-menu-ssize-mb", modelData)
                        }
                    }
                }

            }

            TextSwitch {
                id: kmsgSwitch

                checked: true
                //% "Include Kernel messages"
                text: qsTrId("settings-sailfish_labs-journal-sw-kmsg")
                //% "If disabled, messages from the Kernel will not be captured in the logs"
                description: qsTrId("settings-sailfish_labs-journal-sw-kmsg-desc")
            }

            TextSwitch {
                id: persistSwitch

                checked: false
                //% "Keep logs on Disk"
                text: qsTrId("settings-sailfish_labs-journal-sw-persist")
                //% "If enabled, log messages will be stored on disk and be available after a reboot. It's not recommended to leave this on for extended periods of time."
                description: qsTrId("settings-sailfish_labs-journal-sw-persist-desc")
            }

            ComboBox {
                id: pSizeBox

                property int configValue: -1
                enabled: persistSwitch.checked
                //% "Maximum size on Disk"
                label: qsTrId("settings-sailfish_labs-journal-box-size-p-label")
                //% "Maximum log size when “%1” is enabled"
                //: %1 is the content of settings-sailfish_labs-journal-sw-persist, e.g. 'Keep logs on disk'
                description: qsTrId("settings-sailfish_labs-journal-sw-box-size-p-desc").arg(qsTrId("settings-sailfish_labs-journal-sw-persist"))
                onValueChanged: {
                    configValue = valueConfig.largeSizes[currentIndex]
                }
                menu: ContextMenu {
                    Repeater {
                        model: valueConfig.largeSizes
                        delegate: MenuItem {
                            //% "%1 Megabytes"
                            text: qsTrId("settings-sailfish_labs-journal-menu-lsize-mb").arg(modelData)
                        }
                    }
                }
            }

            Loader {
                id: developerExtras

                active: developerModeSettings.developerModeEnabled
                source: Qt.resolvedUrl("components/DeveloperModeExtras.qml")
                Connections {
                    target: developerExtras.item
                    onForwardToConsoleEnabled: { // TODO
                    }
                    onLogToNetEnabled: { // TODO
                    }
                }
            }
        }
    }

    SequentialAnimation {
        id: applyAndRebootAnimation

        FadeAnimation {
            duration: 600
            target: fadeOutRectangle
            to: 1.0
        }
        ScriptAction {
            script: root.applyAndReboot()
        }
    }
    Rectangle {
        id: fadeOutRectangle

        parent: __silica_applicationwindow_instance
        anchors.fill: parent
        color: "black"
        opacity: 0.0
    }

    DeveloperModeSettings {
        id: developerModeSettings
    }
}

// vim: ft=javascript expandtab ts=4 sw=4 st=4 syntax=qml
