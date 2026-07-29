import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc EmptyState.qml
 * @brief Centered empty roster state with Obsidian & Gold Arcana styling.
 *
 * Displays a dark-fantasy crest with glowing gold D&D emblem title,
 * motivational subtitle, and a prominent create character CTA button.
 */
Rectangle {
    id: root
    color: "transparent"

    signal createRequested()

    ColumnLayout {
        anchors.centerIn: parent
        spacing: Theme.spacingBase
        width: Math.min(420, parent.width - Theme.spacingXL * 2)

        // ── Gold D&D Emblem ──────────────────────────────────────────────
        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            width: 90; height: 90
            radius: 45
            color: Qt.rgba(0.14, 0.12, 0.10, 0.60)
            border.color: Theme.accentSecondary
            border.width: 2

            Image {
                anchors.centerIn: parent
                source: applicationDirUrl + "/assets/dragon.png"
                sourceSize.width: 52; sourceSize.height: 52
                width: 52; height: 52
                fillMode: Image.PreserveAspectFit
            }

            // Outer glow ring
            Rectangle {
                anchors.centerIn: parent
                width: parent.width + 12; height: parent.height + 12
                radius: (parent.width + 12) / 2
                color: "transparent"
                border.color: Qt.rgba(0.94, 0.75, 0.28, 0.12)
                border.width: 1
            }
        }

        Item { height: Theme.spacingSmall }

        // ── Title ────────────────────────────────────────────────────────
        Text {
            text: "D&D 5e"
            color: Theme.accentGold
            font.pixelSize: Theme.fontHero
            font.bold: true
            font.family: Theme.titleFontFamily
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "No hay personajes"
            color: Theme.textPrimary
            font.pixelSize: Theme.fontH1
            font.bold: true
            font.family: Theme.titleFontFamily
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "¡Crea tu primer personaje para empezar la aventura!"
            color: Theme.textSecondary
            font.pixelSize: Theme.fontBody
            font.family: Theme.bodyFontFamily
            Layout.alignment: Qt.AlignHCenter
            horizontalAlignment: Text.AlignHCenter
        }

        Item { height: Theme.spacingSmall }

        // ── Primary CTA Button ───────────────────────────────────────────
        Button {
            id: createBtn
            text: "+ Crear Personaje"
            onClicked: root.createRequested()
            Layout.alignment: Qt.AlignHCenter
            background: Rectangle {
                implicitWidth: 220; implicitHeight: 46
                color: createBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                border.color: Theme.accentGold
                border.width: 2
                radius: Theme.radiusSmall

                Behavior on color { ColorAnimation { duration: 150 } }

                // Amber glow on hover
                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accentGlow
                    visible: createBtn.hovered
                }
            }
            contentItem: Text {
                text: createBtn.text
                color: Theme.accentGold
                font.pixelSize: Theme.fontH3
                font.bold: true
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
