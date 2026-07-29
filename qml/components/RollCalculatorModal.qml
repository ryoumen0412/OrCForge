import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ".."

/**
 * @doc RollCalculatorModal.qml
 * @brief Multi-dice roll calculator dialog with Obsidian & Gold Arcana styling.
 *
 * Supports d4, d6, d8, d10, d20, d100 dice types with configurable count,
 * skill/stat selection, expertise toggle, and detailed result breakdown.
 * Each click of the throw button generates fresh random results.
 */
Dialog {
    id: root
    title: "Tirada de Dado - " + characterName
    modal: true
    anchors.centerIn: parent
    width: parent ? Math.min(520, Math.max(360, parent.width - 40)) : 520
    height: parent ? Math.min(620, Math.max(420, parent.height - 40)) : 620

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

            Image {
                source: applicationDirUrl + "/assets/d20_icon.png"
                sourceSize.width: 22; sourceSize.height: 22
                width: 22; height: 22
                fillMode: Image.PreserveAspectFit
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

    contentItem: ScrollView {
        clip: true
        ScrollBar.vertical.policy: ScrollBar.AsNeeded

        ColumnLayout {
            width: parent.width > 0 ? parent.width - Theme.spacingLarge * 2 : (root.width - 60)
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: Theme.spacingMedium

            // ── 1. Skill/Stat Selector ───────────────────────────────────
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

            // ── 2. Dice Type & Count Row ─────────────────────────────────
            RowLayout {
                spacing: Theme.spacingBase

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: Theme.spacingTiny
                    Text {
                        text: "Tipo de Dado"
                        color: Theme.textSecondary
                        font.pixelSize: Theme.fontCaption
                        font.bold: true
                        font.family: Theme.bodyFontFamily
                    }
                    ComboBox {
                        id: diceTypeCombo
                        Layout.fillWidth: true
                        model: ["d4", "d6", "d8", "d10", "d20", "d100"]
                        currentIndex: 4  // Default to d20
                    }
                }

                ColumnLayout {
                    Layout.preferredWidth: 120
                    spacing: Theme.spacingTiny
                    Text {
                        text: "Cantidad"
                        color: Theme.textSecondary
                        font.pixelSize: Theme.fontCaption
                        font.bold: true
                        font.family: Theme.bodyFontFamily
                    }
                    SpinBox {
                        id: diceCountSpin
                        from: 1; to: 10; value: 1
                        Layout.fillWidth: true
                    }
                }
            }

            // ── 3. Expertise Toggle ──────────────────────────────────────
            CheckBox {
                id: expertiseCheck
                text: "Expertise (Doble Competencia)"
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

            // ── 4. Throw Button ──────────────────────────────────────────
            Button {
                id: throwBtn
                text: "Lanzar Dados"
                Layout.fillWidth: true
                onClicked: {
                    var res = rosterModel.executeMultiRoll(
                        characterId,
                        skillCombo.currentText,
                        diceTypeCombo.currentText,
                        diceCountSpin.value,
                        expertiseCheck.checked
                    )

                    if (res.error) {
                        resultArea.visible = true
                        errorText.text = "Error: " + res.error
                        errorText.visible = true
                        breakdownCol.visible = false
                    } else {
                        errorText.visible = false
                        resultArea.visible = true
                        breakdownCol.visible = true

                        // Individual dice
                        var rollsArr = res.rawRolls
                        var rollStrs = []
                        for (var i = 0; i < rollsArr.length; ++i) {
                            rollStrs.push(rollsArr[i])
                        }
                        diceRollsText.text = rollStrs.join(",  ")
                        diceSumText.text = "Suma: " + res.diceSum

                        // Dice label
                        diceLabel.text = "Dados [" + res.diceType + " x " + res.diceCount + "]"

                        // Modifier
                        var modSign = res.statModifier >= 0 ? "+" : ""
                        modifierText.text = "Mod. (" + res.baseStat + "): " + modSign + res.statModifier

                        // Proficiency
                        if (res.proficiencyBonus > 0) {
                            profText.text = "Proficiency: +" + res.proficiencyBonus
                            profText.visible = true
                        } else {
                            profText.visible = false
                        }

                        // Expertise
                        if (res.expertiseBonus > 0) {
                            expertText.text = "Expertise: +" + res.expertiseBonus
                            expertText.visible = true
                        } else {
                            expertText.visible = false
                        }

                        // Total
                        totalText.text = res.total
                    }
                }
                background: Rectangle {
                    implicitHeight: 44
                    color: throwBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                    border.color: Theme.accentGold
                    border.width: 1
                    radius: Theme.radiusSmall
                    Behavior on color { ColorAnimation { duration: 150 } }

                    Rectangle {
                        anchors.fill: parent
                        radius: parent.radius
                        color: Theme.accentGlow
                        visible: throwBtn.hovered
                    }
                }
                contentItem: Text {
                    text: throwBtn.text
                    color: Theme.accentGold
                    font.bold: true
                    font.pixelSize: Theme.fontH3
                    font.family: Theme.bodyFontFamily
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }

            // ── 5. Result Breakdown ──────────────────────────────────────
            Rectangle {
                id: resultArea
                Layout.fillWidth: true
                implicitHeight: resultContent.implicitHeight + Theme.spacingBase * 2
                color: Qt.rgba(0.0, 0.0, 0.0, 0.35)
                border.color: Theme.borderDark
                radius: Theme.radiusMedium
                visible: false

                ColumnLayout {
                    id: resultContent
                    anchors.fill: parent
                    anchors.margins: Theme.spacingBase
                    spacing: Theme.spacingSmall

                    // Error display
                    Text {
                        id: errorText
                        color: Theme.danger
                        font.pixelSize: Theme.fontBody
                        font.bold: true
                        font.family: Theme.bodyFontFamily
                        visible: false
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                    }

                    // Breakdown cards
                    ColumnLayout {
                        id: breakdownCol
                        visible: false
                        spacing: Theme.spacingSmall
                        Layout.fillWidth: true

                        // ── Dice Results Card ────────────────────────────
                        Rectangle {
                            Layout.fillWidth: true
                            implicitHeight: diceResultCol.implicitHeight + Theme.spacingSmall * 2
                            color: Qt.rgba(0.0, 0.0, 0.0, 0.25)
                            border.color: Theme.borderMedium
                            border.width: 1
                            radius: Theme.radiusSmall

                            ColumnLayout {
                                id: diceResultCol
                                anchors.fill: parent
                                anchors.margins: Theme.spacingSmall
                                spacing: 4

                                Text {
                                    id: diceLabel
                                    color: Theme.accentSecondary
                                    font.pixelSize: Theme.fontCaption
                                    font.bold: true
                                    font.family: Theme.bodyFontFamily
                                }
                                Text {
                                    id: diceRollsText
                                    color: Theme.textPrimary
                                    font.pixelSize: Theme.fontH3
                                    font.bold: true
                                    font.family: Theme.bodyFontFamily
                                    wrapMode: Text.WordWrap
                                    Layout.fillWidth: true
                                }
                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 1
                                    color: Theme.borderDark
                                }
                                Text {
                                    id: diceSumText
                                    color: Theme.accentGold
                                    font.pixelSize: Theme.fontBody
                                    font.bold: true
                                    font.family: Theme.bodyFontFamily
                                }
                            }
                        }

                        // ── Modifiers Card ───────────────────────────────
                        Rectangle {
                            Layout.fillWidth: true
                            implicitHeight: modCol.implicitHeight + Theme.spacingSmall * 2
                            color: Qt.rgba(0.0, 0.0, 0.0, 0.25)
                            border.color: Theme.borderMedium
                            border.width: 1
                            radius: Theme.radiusSmall

                            ColumnLayout {
                                id: modCol
                                anchors.fill: parent
                                anchors.margins: Theme.spacingSmall
                                spacing: 4

                                Text {
                                    text: "Modificadores"
                                    color: Theme.accentSecondary
                                    font.pixelSize: Theme.fontCaption
                                    font.bold: true
                                    font.family: Theme.bodyFontFamily
                                }
                                Text {
                                    id: modifierText
                                    color: Theme.textPrimary
                                    font.pixelSize: Theme.fontBody
                                    font.family: Theme.bodyFontFamily
                                }
                                Text {
                                    id: profText
                                    color: Theme.textPrimary
                                    font.pixelSize: Theme.fontBody
                                    font.family: Theme.bodyFontFamily
                                    visible: false
                                }
                                Text {
                                    id: expertText
                                    color: Theme.textPrimary
                                    font.pixelSize: Theme.fontBody
                                    font.family: Theme.bodyFontFamily
                                    visible: false
                                }
                            }
                        }

                        // ── Total Banner ─────────────────────────────────
                        Rectangle {
                            Layout.fillWidth: true
                            implicitHeight: 56
                            color: Qt.rgba(0.94, 0.75, 0.28, 0.10)
                            border.color: Theme.accentGold
                            border.width: 2
                            radius: Theme.radiusMedium

                            RowLayout {
                                anchors.centerIn: parent
                                spacing: Theme.spacingBase

                                Text {
                                    text: "TOTAL"
                                    color: Theme.accentSecondary
                                    font.pixelSize: Theme.fontH3
                                    font.bold: true
                                    font.family: Theme.titleFontFamily
                                    font.letterSpacing: 2
                                }
                                Text {
                                    id: totalText
                                    text: "0"
                                    color: Theme.accentGold
                                    font.pixelSize: Theme.fontHero
                                    font.bold: true
                                    font.family: Theme.titleFontFamily
                                }
                            }
                        }
                    }
                }
            }

            // Placeholder when no roll has been made
            Text {
                id: placeholderText
                text: "Selecciona skill/stat, dado y cantidad, luego presiona Lanzar Dados"
                color: Theme.textDim
                font.pixelSize: Theme.fontBody
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                visible: !resultArea.visible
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
