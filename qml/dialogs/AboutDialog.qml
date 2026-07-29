import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc AboutDialog.qml
 * @brief About dialog with Obsidian & Gold Arcana styling.
 */
Dialog {
    id: root
    title: "Acerca de OrCForge"
    modal: true
    anchors.centerIn: parent
    width: parent ? Math.min(440, Math.max(320, parent.width - 40)) : 440
    height: parent ? Math.min(420, Math.max(300, parent.height - 40)) : 420

    background: Rectangle {
        color: Theme.cardBackgroundSolid
        border.color: Theme.accentGold
        border.width: 2
        radius: Theme.radiusLarge
    }

    contentItem: ColumnLayout {
        spacing: Theme.spacingMedium
        anchors.margins: Theme.spacingBase

        // Gold emblem
        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            width: 50; height: 50
            radius: 25
            color: Qt.rgba(0.94, 0.75, 0.28, 0.10)
            border.color: Theme.accentSecondary
            border.width: 1

            Image {
                anchors.centerIn: parent
                source: applicationDirUrl + "/assets/dragon.png"
                sourceSize.width: 32; sourceSize.height: 32
                width: 32; height: 32
                fillMode: Image.PreserveAspectFit
            }
        }

        Text {
            text: "OrCForge"
            color: Theme.accentGold
            font.pixelSize: Theme.fontH1
            font.bold: true
            font.family: Theme.titleFontFamily
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "Versión 1.0.0 (C++20 & Qt Quick QML Edition)"
            color: Theme.textDim
            font.pixelSize: Theme.fontCaption
            font.family: Theme.bodyFontFamily
            Layout.alignment: Qt.AlignHCenter
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: Theme.borderDark
        }

        Text {
            text: "Gestor de personajes de D&D 5e con motor de reglas integrado, persistencia SQLite, exportación portable Base64 JSON e interfaz responsiva acelerada por GPU."
            color: Theme.textPrimary
            font.pixelSize: Theme.fontBody
            font.family: Theme.bodyFontFamily
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        Text {
            text: "• C++20 Clean Architecture\n• Qt6 Quick / QML Hardware-Accelerated UI\n• Persistence: SQLite3 & Base64 JSON\n• Reglas D&D 5e: Competencias, Expertise, Escalado"
            color: Theme.textSecondary
            font.pixelSize: Theme.fontCaption
            font.family: Theme.bodyFontFamily
            Layout.fillWidth: true
        }
    }

    footer: DialogButtonBox {
        background: Rectangle { color: "transparent" }

        Button {
            id: closeBtn
            text: "Cerrar"
            DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole
            onClicked: root.accept()
            background: Rectangle {
                implicitWidth: 100; implicitHeight: 34
                color: closeBtn.hovered ? Theme.buttonHover : Theme.buttonPrimary
                border.color: Theme.borderDark
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }
            }
            contentItem: Text {
                text: "Cerrar"
                color: Theme.textSecondary
                font.bold: true
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }
}
