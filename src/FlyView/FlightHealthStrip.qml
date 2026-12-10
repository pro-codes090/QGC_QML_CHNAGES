import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

import QGroundControl

Column {
    id: root

    spacing: 6

    property var health: QGroundControl.flightHealth

    function pillColor(color) {
        return color ? color : "#4CAF50"
    }

    // ---------- Health strip ----------
    Rectangle {
        id:         strip
        radius:     6
        color:      "#CC000000"
        width:      row.width + 24
        height:     44

        Row {
            id:      row
            anchors.centerIn: parent
            spacing: 16

            Rectangle {
                width: 108; height: 32; radius: 5
                color: "transparent"
                border.width: 2
                border.color: pillColor(root.health.batteryColor)
                Column {
                    anchors.centerIn: parent
                    Text { color: "#AAAAAA"; font.pixelSize: 9; text: "BATTERY" }
                    Text { color: pillColor(root.health.batteryColor); font.pixelSize: 14; font.bold: true
                           text: root.health.batteryPercent + "%" }
                }
            }

            Rectangle {
                width: 108; height: 32; radius: 5
                color: "transparent"
                border.width: 2
                border.color: pillColor(root.health.gpsColor)
                Column {
                    anchors.centerIn: parent
                    Text { color: "#AAAAAA"; font.pixelSize: 9; text: "GPS" }
                    Text { color: pillColor(root.health.gpsColor); font.pixelSize: 14; font.bold: true
                           text: root.health.gpsSats + " sats" }
                }
            }

            Rectangle {
                width: 108; height: 32; radius: 5
                color: "transparent"
                border.width: 2
                border.color: pillColor(root.health.linkColor)
                Column {
                    anchors.centerIn: parent
                    Text { color: "#AAAAAA"; font.pixelSize: 9; text: "LINK" }
                    Text { color: pillColor(root.health.linkColor); font.pixelSize: 14; font.bold: true
                           text: root.health.linkOk ? "OK" : "LOST" }
                }
            }
        }
    }

    // ---------- Alert banner ----------
    Rectangle {
        id:         banner
        visible:    root.health.alert !== ""
        radius:     6
        color:      pillColor(root.health.overallColor)
        width:      bannerText.width + 28
        height:     30

        Text {
            id:          bannerText
            anchors.centerIn: parent
            color:       "white"
            font.bold:   true
            font.pixelSize: 15
            text:        root.health.alert
        }
    }
}