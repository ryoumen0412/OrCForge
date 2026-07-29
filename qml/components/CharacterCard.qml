import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc CharacterCard.qml
 * @brief Horizontal character card matching the Obsidian & Gold proposal.
 *
 * Layout: gold-ringed portrait (left), character info + action icons (center),
 * d20 roll button (right), stat pills row (bottom).
 */
Rectangle {
    id: root
    width: parent ? parent.width : 500
    height: 200
    color: hoverArea.containsMouse ? Theme.cardBackgroundHover : Theme.cardBackground
    border.color: hoverArea.containsMouse ? Theme.accentSecondary : Theme.borderMedium
    border.width: 1
    radius: Theme.radiusMedium

    Behavior on color { ColorAnimation { duration: 200 } }
    Behavior on border.color { ColorAnimation { duration: 200 } }

    signal editRequested(string charId)
    signal deleteRequested(string charId)
    signal rollRequested(string charId, string charName, string charClass)

    MouseArea {
        id: hoverArea
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.NoButton
    }

    // Subtle gold top-edge highlight on hover
    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.topMargin: -1
        anchors.leftMargin: parent.radius
        anchors.rightMargin: parent.radius
        height: 1
        color: hoverArea.containsMouse ? Qt.rgba(0.94, 0.75, 0.28, 0.40) : Qt.rgba(0.94, 0.75, 0.28, 0.10)
        Behavior on color { ColorAnimation { duration: 200 } }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Theme.spacingMedium
        spacing: Theme.spacingSmall

        // ── Top Row: Portrait | Info | D20 ───────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: Theme.spacingBase

            // ── Portrait with Gold Ring ──────────────────────────────────
            Item {
                Layout.preferredWidth: 80
                Layout.preferredHeight: 80
                Layout.alignment: Qt.AlignVCenter

                // Outer glow ring
                Rectangle {
                    anchors.centerIn: parent
                    width: 84; height: 84
                    radius: 42
                    color: "transparent"
                    border.color: hoverArea.containsMouse
                        ? Qt.rgba(0.94, 0.75, 0.28, 0.35)
                        : Qt.rgba(0.94, 0.75, 0.28, 0.12)
                    border.width: 1
                    Behavior on border.color { ColorAnimation { duration: 200 } }
                }

                // Portrait frame
                Rectangle {
                    anchors.centerIn: parent
                    width: 76; height: 76
                    radius: 38
                    color: Theme.surfaceDark
                    border.color: Theme.accentGold
                    border.width: 2
                    clip: true

                    Image {
                        id: avatarImage
                        anchors.fill: parent
                        source: (model.imagePath && model.imagePath !== "") ? model.imagePath : (applicationDirUrl + "/assets/pfp_placeholder.png")
                        fillMode: Image.PreserveAspectCrop
                        onStatusChanged: {
                            if (status === Image.Error && source !== (applicationDirUrl + "/assets/pfp_placeholder.png")) {
                                source = applicationDirUrl + "/assets/pfp_placeholder.png"
                            }
                        }
                    }
                }
            }

            // ── Character Info (center) ──────────────────────────────────
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 2

                // Name + Action Icons Row
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 6

                    Text {
                        text: model.name
                        color: Theme.textPrimary
                        font.pixelSize: Theme.fontH2
                        font.bold: true
                        font.family: Theme.titleFontFamily
                        Layout.fillWidth: true
                        elide: Text.ElideRight
                    }

                    // Action icon buttons
                    Button {
                        id: editBtn
                        Layout.preferredWidth: 36; Layout.preferredHeight: 36
                        onClicked: root.editRequested(model.id)
                        ToolTip.visible: editBtn.hovered
                        ToolTip.text: "Editar Personaje"
                        background: Rectangle {
                            color: editBtn.hovered ? Theme.buttonHover : Qt.rgba(0.15, 0.13, 0.11, 0.60)
                            border.color: editBtn.hovered ? Theme.accentGold : Theme.borderDark
                            border.width: 1
                            radius: Theme.radiusSmall
                            Behavior on color { ColorAnimation { duration: 150 } }
                            Behavior on border.color { ColorAnimation { duration: 150 } }
                        }
                        contentItem: Image {
                            source: applicationDirUrl + "/assets/icon_edit.png"
                            sourceSize.width: 20; sourceSize.height: 20
                            fillMode: Image.PreserveAspectFit
                            opacity: editBtn.hovered ? 1.0 : 0.85
                        }
                    }

                    Button {
                        id: viewBtn
                        Layout.preferredWidth: 36; Layout.preferredHeight: 36
                        onClicked: root.editRequested(model.id)
                        ToolTip.visible: viewBtn.hovered
                        ToolTip.text: "Ver Personaje"
                        background: Rectangle {
                            color: viewBtn.hovered ? Theme.buttonHover : Qt.rgba(0.15, 0.13, 0.11, 0.60)
                            border.color: viewBtn.hovered ? Theme.accentGold : Theme.borderDark
                            border.width: 1
                            radius: Theme.radiusSmall
                            Behavior on color { ColorAnimation { duration: 150 } }
                            Behavior on border.color { ColorAnimation { duration: 150 } }
                        }
                        contentItem: Image {
                            source: applicationDirUrl + "/assets/icon_view.png"
                            sourceSize.width: 20; sourceSize.height: 20
                            fillMode: Image.PreserveAspectFit
                            opacity: viewBtn.hovered ? 1.0 : 0.85
                        }
                    }

                    Button {
                        id: deleteBtn
                        Layout.preferredWidth: 36; Layout.preferredHeight: 36
                        onClicked: root.deleteRequested(model.id)
                        ToolTip.visible: deleteBtn.hovered
                        ToolTip.text: "Eliminar Personaje"
                        background: Rectangle {
                            color: deleteBtn.hovered ? Qt.rgba(0.90, 0.33, 0.29, 0.30) : Qt.rgba(0.90, 0.33, 0.29, 0.15)
                            border.color: deleteBtn.hovered ? Theme.danger : Qt.rgba(0.90, 0.33, 0.29, 0.50)
                            border.width: 1
                            radius: Theme.radiusSmall
                            Behavior on color { ColorAnimation { duration: 150 } }
                            Behavior on border.color { ColorAnimation { duration: 150 } }
                        }
                        contentItem: Image {
                            source: applicationDirUrl + "/assets/icon_delete.png"
                            sourceSize.width: 20; sourceSize.height: 20
                            fillMode: Image.PreserveAspectFit
                            opacity: deleteBtn.hovered ? 1.0 : 0.85
                        }
                    }
                }

                // Class + Level
                Text {
                    text: "Level " + model.level + "  " + model.characterClass
                    color: Theme.textSecondary
                    font.pixelSize: Theme.fontBody
                    font.family: Theme.bodyFontFamily
                }

                // XP bar placeholder
                RowLayout {
                    spacing: Theme.spacingSmall
                    Layout.fillWidth: true

                    Text {
                        text: "XP"
                        color: Theme.textDim
                        font.pixelSize: Theme.fontCaption
                        font.family: Theme.bodyFontFamily
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 4
                        radius: 2
                        color: Theme.borderDark

                        Rectangle {
                            width: parent.width * 0.65
                            height: parent.height
                            radius: parent.radius
                            color: Theme.accentSecondary
                        }
                    }

                    // Level badge
                    Rectangle {
                        implicitWidth: lvlBadgeText.implicitWidth + 12
                        implicitHeight: 18
                        radius: 3
                        color: Qt.rgba(0.0, 0.0, 0.0, 0.30)
                        border.color: Theme.borderDark
                        border.width: 1

                        Text {
                            id: lvlBadgeText
                            anchors.centerIn: parent
                            text: "[LVL " + model.level + "]"
                            color: Theme.textDim
                            font.pixelSize: Theme.fontMicro
                            font.bold: true
                            font.family: Theme.bodyFontFamily
                        }
                    }
                }

                Item { Layout.fillHeight: true }
            }

            // ── D20 Roll Button (right side) ─────────────────────────────
            Item {
                Layout.preferredWidth: 70
                Layout.preferredHeight: 70
                Layout.alignment: Qt.AlignVCenter

                MouseArea {
                    id: d20MouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.rollRequested(model.id, model.name, model.characterClass)
                }

                // Glow ring on hover
                Rectangle {
                    anchors.centerIn: parent
                    width: 72; height: 72
                    radius: 36
                    color: "transparent"
                    border.color: d20MouseArea.containsMouse
                        ? Qt.rgba(0.94, 0.75, 0.28, 0.40)
                        : Qt.rgba(0.94, 0.75, 0.28, 0.08)
                    border.width: 1
                    Behavior on border.color { ColorAnimation { duration: 200 } }
                }

                // D20 icon
                Image {
                    anchors.centerIn: parent
                    source: applicationDirUrl + "/assets/d20_icon.png"
                    sourceSize.width: 56
                    sourceSize.height: 56
                    width: 56; height: 56
                    fillMode: Image.PreserveAspectFit
                    opacity: d20MouseArea.containsMouse ? 1.0 : 0.75
                    Behavior on opacity { NumberAnimation { duration: 200 } }
                    scale: d20MouseArea.containsMouse ? 1.10 : 1.0
                    Behavior on scale { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }
                }

                // "ROLL" label
                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: -2
                    text: "ROLL"
                    color: Theme.accentGold
                    font.pixelSize: Theme.fontMicro
                    font.bold: true
                    font.family: Theme.bodyFontFamily
                    font.letterSpacing: 1
                }
            }
        }

        // ── Bottom: Stat Pills Row ───────────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spacingTiny

            Repeater {
                model: ["STR", "DEX", "CON", "INT", "WIS", "CHA"]

                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 44
                    color: Qt.rgba(0.0, 0.0, 0.0, 0.30)
                    border.color: Theme.borderMedium
                    border.width: 1
                    radius: Theme.radiusSmall

                    Column {
                        anchors.centerIn: parent
                        spacing: 0

                        Text {
                            text: modelData
                            color: Theme.accentGold
                            font.pixelSize: Theme.fontMicro
                            font.bold: true
                            font.family: Theme.bodyFontFamily
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                        Text {
                            text: root.getStatVal(modelData)
                            color: Theme.textPrimary
                            font.pixelSize: Theme.fontH3
                            font.bold: true
                            font.family: Theme.bodyFontFamily
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }
                }
            }
        }
    }

    // ── Helper Functions ─────────────────────────────────────────────────
    function getStatVal(statName) {
        if (model.stats && model.stats[statName] !== undefined) {
            return model.stats[statName]
        }
        return 10
    }

    function getStatMod(statName) {
        if (model.modifiers && model.modifiers[statName] !== undefined) {
            return model.modifiers[statName]
        }
        return 0
    }
}
