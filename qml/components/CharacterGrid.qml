import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc CharacterGrid.qml
 * @brief Two-column scrollable grid of CharacterCards matching the proposal layout.
 *
 * Includes a "Character Roster" section header and a responsive 2-column grid
 * that adapts card widths to fill available space.
 */
ScrollView {
    id: root
    clip: true

    signal editRequested(string charId)
    signal deleteRequested(string charId)
    signal rollRequested(string charId, string charName, string charClass)

    Flickable {
        contentWidth: root.width
        contentHeight: gridContent.height + Theme.spacingXL * 2

        ColumnLayout {
            id: gridContent
            width: root.width - Theme.spacingLarge * 2
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: Theme.spacingLarge
            spacing: Theme.spacingBase

            // Section Header
            Text {
                text: "Character Roster"
                color: Theme.textPrimary
                font.pixelSize: Theme.fontH1
                font.bold: true
                font.family: Theme.titleFontFamily
                font.italic: true
                Layout.fillWidth: true
            }

            // 2-column grid using GridLayout
            GridLayout {
                id: cardGrid
                Layout.fillWidth: true
                columns: 2
                columnSpacing: Theme.spacingBase
                rowSpacing: Theme.spacingBase

                Repeater {
                    model: rosterModel

                    CharacterCard {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 200
                        onEditRequested: (id) => root.editRequested(id)
                        onDeleteRequested: (id) => root.deleteRequested(id)
                        onRollRequested: (id, name, charClass) => root.rollRequested(id, name, charClass)
                    }
                }
            }
        }
    }
}
