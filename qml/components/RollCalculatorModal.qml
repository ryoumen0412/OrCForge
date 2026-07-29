import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc RollCalculatorModal.qml
 * @brief D20 roll calculator dialog with Obsidian & Gold Arcana styling.
 *
 * Features an obsidian surface, gold border frame, styled form inputs,
 * animated roll button, and itemized modifier breakdown result display.
 */
Dialog {
    id: root
    title: "Tirada de Dado - " + characterName
    modal: true
    anchors.centerIn: parent
    width: parent ? Math.min(460, Math.max(320, parent.width - 40)) : 460
    height: parent ? Math.min(540, Math.max(360, parent.height - 40)) : 540

    property string characterId: ""
    property string characterName: ""
    property string characterClass: ""

    background: Rectangle {
        color: Theme.cardBackgroundSolid
        border.color: Theme.accentGold
        border.width: 2
        radius: Theme.radiusLarge
    }

    header: Rectangle {
        height: 50
        color: "transparent"

        // Gold bottom accent
        Rectangle {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: Theme.spacingLarge
            anchors.rightMargin: Theme.spacingLarge
            height: 1
            color: Theme.borderDark
        }

        RowLayout {
            anchors.centerIn: parent
            spacing: Theme.spacingSmall

            Text {
                text: "🎲"
                font.pixelSize: 20
            }
            Text {
                text: "Tirada D&D 5e — " + characterName
                color: Theme.accentGold
                font.pixelSize: Theme.fontH2
                font.bold: true
                font.family: Theme.titleFontFamily
            }
        }
    }

    contentItem: ColumnLayout {
        spacing: Theme.spacingMedium

        // ── Dice Input ───────────────────────────────────────────────────
        ColumnLayout {
            spacing: Theme.spacingTiny
            Text {
                text: "Resultado d20 Físico"
                color: Theme.textSecondary
                font.pixelSize: Theme.fontCaption
                font.bold: true
                font.family: Theme.bodyFontFamily
            }
            SpinBox {
                id: diceInput
                from: 1; to: 20; value: 10
                Layout.fillWidth: true
            }
        }

        // ── Skill/Stat Selector ──────────────────────────────────────────
        ColumnLayout {
            spacing: Theme.spacingTiny
            Text {
                text: "Skill o Stat"
                color: Theme.textSecondary
                font.pixelSize: Theme.fontCaption
                font.bold: true
                font.family: Theme.bodyFontFamily
            }
            ComboBox {
                id: skillCombo
                Layout.fillWidth: true
                model: [
                    "STR", "DEX", "CON", "INT", "WIS", "CHA",
                    "Athletics", "Acrobatics", "Sleight of Hand", "Stealth",
                    "Arcana", "History", "Investigation", "Nature", "Religion",
                    "Animal Handling", "Insight", "Medicine", "Perception", "Survival",
                    "Deception", "Intimidation", "Performance", "Persuasion"
                ]
            }
        }

        // ── Expertise Toggle ─────────────────────────────────────────────
        CheckBox {
            id: expertiseCheck
            text: "+2 Expertise (Doble Competencia)"
            visible: characterClass === "Rogue" || characterClass === "Bard"
            enabled: visible
            contentItem: Text {
                text: parent.text
                color: Theme.accentGold
                font.pixelSize: Theme.fontBody
                font.bold: true
                font.family: Theme.bodyFontFamily
                leftPadding: parent.indicator.width + Theme.spacingSmall
            }
        }

        // ── Calculate Button ─────────────────────────────────────────────
        Button {
            id: calcBtn
            text: "⚔  Calcular Tirada"
            Layout.fillWidth: true
            onClicked: {
                var res = rosterModel.calculateRoll(characterId, diceInput.value, skillCombo.currentText, expertiseCheck.checked)
                if (res.error) {
                    resultText.text = "Error: " + res.error
                    resultText.color = Theme.danger
                } else {
                    var str = "🎯 TIRADA: " + res.skillUsed + "\n\n"
                    str += "  Dado d20:       " + res.diceResult + "\n"
                    str += "  Mod. (" + res.baseStat + "):     " + (res.statModifier >= 0 ? "+" : "") + res.statModifier + "\n"
                    if (res.proficiencyBonus > 0) {
                        str += "  Proficiency:   +" + res.proficiencyBonus + "\n"
                    }
                    if (res.expertiseBonus > 0) {
                        str += "  Expertise:     +" + res.expertiseBonus + "\n"
                    }
                    str += "\n━━━━━━━━━━━━━━━━━━━━\n"
                    str += "  🎲 TOTAL:       " + res.total
                    resultText.text = str
                    resultText.color = Theme.accentGold
                }
            }
            background: Rectangle {
                implicitHeight: 40
                color: calcBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                border.color: Theme.accentGold
                border.width: 1
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }

                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accentGlow
                    visible: calcBtn.hovered
                }
            }
            contentItem: Text {
                text: calcBtn.text
                color: Theme.accentGold
                font.bold: true
                font.pixelSize: Theme.fontH3
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        // ── Result Display ───────────────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: Qt.rgba(0.0, 0.0, 0.0, 0.35)
            border.color: Theme.borderDark
            radius: Theme.radiusMedium

            Text {
                id: resultText
                anchors.centerIn: parent
                width: parent.width - Theme.spacingLarge * 2
                text: "Ingresa el valor del d20 y presiona Calcular"
                color: Theme.textSecondary
                font.pixelSize: Theme.fontBody
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
            }
        }
    }

    footer: DialogButtonBox {
        background: Rectangle { color: "transparent" }

        Button {
            id: closeBtn
            text: "Cerrar"
            DialogButtonBox.buttonRole: DialogButtonBox.RejectRole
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
