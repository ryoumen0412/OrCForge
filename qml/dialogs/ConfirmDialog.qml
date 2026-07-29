import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc ConfirmDialog.qml
 * @brief Confirmation dialog with Obsidian & Gold Arcana styling.
 */
Dialog {
    id: root
    title: "Confirmar Acción"
    modal: true
    anchors.centerIn: parent
    width: 420
    height: 230

    property string message: ""
    signal confirmed()

    background: Rectangle {
        color: Theme.cardBackgroundSolid
        border.color: Theme.danger
        border.width: 2
        radius: Theme.radiusLarge
    }

    contentItem: ColumnLayout {
        spacing: Theme.spacingBase
        anchors.margins: Theme.spacingBase

        Text {
            text: "⚠️  " + root.title
            color: Theme.danger
            font.pixelSize: Theme.fontH2
            font.bold: true
            font.family: Theme.titleFontFamily
        }

        Text {
            text: root.message
            color: Theme.textPrimary
            font.pixelSize: Theme.fontBody
            font.family: Theme.bodyFontFamily
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }
    }

    footer: DialogButtonBox {
        background: Rectangle { color: "transparent" }

        Button {
            id: cancelBtn
            text: "Cancelar"
            DialogButtonBox.buttonRole: DialogButtonBox.RejectRole
            onClicked: root.reject()
            background: Rectangle {
                implicitWidth: 100; implicitHeight: 34
                color: cancelBtn.hovered ? Theme.buttonHover : Theme.buttonPrimary
                border.color: Theme.borderDark
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }
            }
            contentItem: Text {
                text: "Cancelar"
                color: Theme.textSecondary
                font.bold: true
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Button {
            id: confirmBtn
            text: "🗑️  Confirmar"
            DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole
            onClicked: {
                root.confirmed()
                root.accept()
            }
            background: Rectangle {
                implicitWidth: 130; implicitHeight: 34
                color: confirmBtn.hovered ? Theme.dangerHover : Theme.danger
                border.color: Theme.dangerHover
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }
            }
            contentItem: Text {
                text: "🗑️  Confirmar"
                color: Theme.textPrimary
                font.bold: true
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }
}
