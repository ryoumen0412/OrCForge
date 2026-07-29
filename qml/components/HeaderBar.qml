import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc HeaderBar.qml
 * @brief Top navigation header for OrCForge with Obsidian & Gold styling.
 *
 * Features the dragon logo with gold ring frame, brand title, character count,
 * polished action buttons with hover transitions, and a prominent gold-bordered CTA.
 */
Rectangle {
    id: root
    height: 64
    color: Qt.rgba(0.05, 0.04, 0.04, 0.85)

    signal newCharacterRequested()
    signal importRequested()
    signal exportRequested()
    signal reloadRequested()

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: Theme.spacingLarge
        anchors.rightMargin: Theme.spacingLarge
        spacing: Theme.spacingBase

        // ── Dragon Logo with Gold Ring ───────────────────────────────────
        Rectangle {
            width: 44; height: 44
            radius: 22
            color: "transparent"
            border.color: Theme.accentSecondary
            border.width: 2
            Layout.alignment: Qt.AlignVCenter

            Image {
                anchors.centerIn: parent
                source: applicationDirUrl + "/assets/dragon.png"
                sourceSize.width: 34
                sourceSize.height: 34
                width: 34; height: 34
                fillMode: Image.PreserveAspectFit
            }
        }

        // ── Brand Title ──────────────────────────────────────────────────
        Text {
            text: "OrCForge"
            color: Theme.accentGold
            font.pixelSize: Theme.fontH1
            font.bold: true
            font.family: Theme.titleFontFamily
            Layout.alignment: Qt.AlignVCenter
        }

        // ── Subtitle / Character Count ───────────────────────────────────
        Text {
            text: "D&D 5e"
            color: Theme.textDim
            font.pixelSize: Theme.fontCaption
            font.family: Theme.bodyFontFamily
            font.italic: true
            Layout.alignment: Qt.AlignVCenter
        }

        Item { Layout.fillWidth: true }

        // ── Action Buttons ───────────────────────────────────────────────

        // Import Button
        Button {
            id: importBtn
            text: "Importar"
            onClicked: root.importRequested()
            Layout.alignment: Qt.AlignVCenter
            background: Rectangle {
                implicitWidth: 120; implicitHeight: 38
                color: importBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                border.color: importBtn.hovered ? Theme.accentGold : Theme.accentSecondary
                border.width: 1.5
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }
                Behavior on border.color { ColorAnimation { duration: 150 } }

                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accentGlow
                    visible: importBtn.hovered
                }
            }
            contentItem: RowLayout {
                spacing: 6
                Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                Image {
                    source: applicationDirUrl + "/assets/icon_import.png"
                    sourceSize.width: 15; sourceSize.height: 15
                    fillMode: Image.PreserveAspectFit
                    opacity: 1.0
                }
                Text {
                    text: importBtn.text
                    color: Theme.accentGold
                    font.pixelSize: Theme.fontBody
                    font.bold: true
                    font.family: Theme.bodyFontFamily
                }
            }
        }

        // Export Button
        Button {
            id: exportBtn
            text: "Exportar"
            onClicked: root.exportRequested()
            Layout.alignment: Qt.AlignVCenter
            background: Rectangle {
                implicitWidth: 120; implicitHeight: 38
                color: exportBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                border.color: exportBtn.hovered ? Theme.accentGold : Theme.accentSecondary
                border.width: 1.5
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }
                Behavior on border.color { ColorAnimation { duration: 150 } }

                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accentGlow
                    visible: exportBtn.hovered
                }
            }
            contentItem: RowLayout {
                spacing: 6
                Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                Image {
                    source: applicationDirUrl + "/assets/icon_export.png"
                    sourceSize.width: 15; sourceSize.height: 15
                    fillMode: Image.PreserveAspectFit
                    opacity: 1.0
                }
                Text {
                    text: exportBtn.text
                    color: Theme.accentGold
                    font.pixelSize: Theme.fontBody
                    font.bold: true
                    font.family: Theme.bodyFontFamily
                }
            }
        }

        // Reload Button
        Button {
            id: reloadBtn
            onClicked: root.reloadRequested()
            Layout.alignment: Qt.AlignVCenter
            background: Rectangle {
                implicitWidth: 38; implicitHeight: 38
                color: reloadBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                border.color: reloadBtn.hovered ? Theme.accentGold : Theme.accentSecondary
                border.width: 1.5
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }
                Behavior on border.color { ColorAnimation { duration: 150 } }

                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accentGlow
                    visible: reloadBtn.hovered
                }
            }
            contentItem: Image {
                source: applicationDirUrl + "/assets/icon_reload.png"
                sourceSize.width: 16; sourceSize.height: 16
                fillMode: Image.PreserveAspectFit
                opacity: 1.0
                Behavior on opacity { NumberAnimation { duration: 150 } }
            }
        }

        // ── Primary CTA: New Character ───────────────────────────────────
        Button {
            id: newCharBtn
            text: "+ Nuevo Personaje"
            onClicked: root.newCharacterRequested()
            Layout.alignment: Qt.AlignVCenter
            background: Rectangle {
                implicitWidth: 180; implicitHeight: 38
                color: newCharBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                border.color: Theme.accentGold
                border.width: 2
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }

                // Subtle amber glow on hover
                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accentGlow
                    visible: newCharBtn.hovered
                }
            }
            contentItem: Text {
                text: newCharBtn.text
                color: Theme.accentGold
                font.pixelSize: Theme.fontBody
                font.bold: true
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
