import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import ".."

/**
 * @doc CharacterFormDialog.qml
 * @brief Character creation/edit dialog with Obsidian & Gold Arcana styling.
 *
 * Organized into structured section cards (Identidad, Atributos, Competencias)
 * with gold accent labels, styled inputs, and action buttons.
 */
Dialog {
    id: root
    title: editingId === "" ? "Crear Nuevo Personaje" : "Editar Personaje"
    modal: true
    anchors.centerIn: parent
    width: parent ? Math.min(640, Math.max(360, parent.width - 40)) : 640
    height: parent ? Math.min(760, Math.max(400, parent.height - 40)) : 760

    property string editingId: ""
    property string selectedImagePath: ""

    background: Rectangle {
        color: Theme.cardBackgroundSolid
        border.color: Theme.accentGold
        border.width: 2
        radius: Theme.radiusLarge
    }

    // ── Header ───────────────────────────────────────────────────────────
    header: Rectangle {
        height: 52
        color: "transparent"

        Rectangle {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: Theme.spacingLarge
            anchors.rightMargin: Theme.spacingLarge
            height: 1
            color: Theme.borderDark
        }

        Text {
            anchors.centerIn: parent
            text: root.editingId === "" ? "Crear Nuevo Personaje" : "Editar Personaje"
            color: Theme.accentGold
            font.pixelSize: Theme.fontH2
            font.bold: true
            font.family: Theme.titleFontFamily
        }
    }

    // ── Content ──────────────────────────────────────────────────────────
    contentItem: ScrollView {
        id: formScrollView
        clip: true
        ScrollBar.vertical.policy: ScrollBar.AsNeeded

        ColumnLayout {
            width: formScrollView.availableWidth > 0 ? formScrollView.availableWidth : (root.width - 60)
            spacing: Theme.spacingBase

            // ═══════════════════════════════════════════════════════════════
            // SECTION: Identidad
            // ═══════════════════════════════════════════════════════════════
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: identityCol.implicitHeight + Theme.spacingBase * 2
                color: Qt.rgba(0.0, 0.0, 0.0, 0.20)
                border.color: Theme.borderDark
                radius: Theme.radiusMedium

                ColumnLayout {
                    id: identityCol
                    anchors.fill: parent
                    anchors.margins: Theme.spacingBase
                    spacing: Theme.spacingMedium

                    // Section Header
                    Text {
                        text: "Identidad"
                        color: Theme.accentGold
                        font.pixelSize: Theme.fontH3
                        font.bold: true
                        font.family: Theme.titleFontFamily
                    }

                    // Name
                    ColumnLayout {
                        spacing: Theme.spacingTiny
                        Text {
                            text: "Nombre"
                            color: Theme.textSecondary
                            font.pixelSize: Theme.fontCaption
                            font.bold: true
                            font.family: Theme.bodyFontFamily
                        }
                        TextField {
                            id: nameField
                            placeholderText: "Nombre del personaje"
                            Layout.fillWidth: true
                        }
                    }

                    // Class & Level Row
                    RowLayout {
                        spacing: Theme.spacingBase

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: Theme.spacingTiny
                            Text {
                                text: "Clase"
                                color: Theme.textSecondary
                                font.pixelSize: Theme.fontCaption
                                font.bold: true
                                font.family: Theme.bodyFontFamily
                            }
                            ComboBox {
                                id: classCombo
                                model: typeof formViewModel !== "undefined" && formViewModel ? formViewModel.dndClasses : []
                                Layout.fillWidth: true
                            }
                        }

                        ColumnLayout {
                            Layout.preferredWidth: 120
                            spacing: Theme.spacingTiny
                            Text {
                                text: "Nivel (1-30)"
                                color: Theme.textSecondary
                                font.pixelSize: Theme.fontCaption
                                font.bold: true
                                font.family: Theme.bodyFontFamily
                            }
                            SpinBox {
                                id: levelSpin
                                from: 1; to: 30; value: 1
                                Layout.fillWidth: true
                            }
                        }
                    }

                    // Avatar Image Row
                    RowLayout {
                        spacing: Theme.spacingBase

                        Rectangle {
                            width: 72; height: 72
                            radius: 36
                            color: Theme.surfaceDark
                            border.color: Theme.accentSecondary
                            border.width: 2
                            clip: true

                            Image {
                                anchors.fill: parent
                                source: root.selectedImagePath !== "" ? root.selectedImagePath : applicationDirUrl + "/assets/pfp_placeholder.png"
                                fillMode: Image.PreserveAspectCrop
                            }
                        }

                        ColumnLayout {
                            spacing: Theme.spacingSmall

                            Button {
                                id: selectImgBtn
                                text: "Seleccionar Imagen"
                                onClicked: fileDialog.open()
                                background: Rectangle {
                                    implicitHeight: 30
                                    color: selectImgBtn.hovered ? Theme.buttonHover : Theme.buttonPrimary
                                    border.color: Theme.borderDark
                                    radius: Theme.radiusSmall
                                    Behavior on color { ColorAnimation { duration: 150 } }
                                }
                                contentItem: Text {
                                    text: selectImgBtn.text
                                    color: Theme.textSecondary
                                    font.pixelSize: Theme.fontCaption
                                    font.family: Theme.bodyFontFamily
                                    verticalAlignment: Text.AlignVCenter
                                }
                            }

                            Button {
                                id: removeImgBtn
                                text: "Quitar Imagen"
                                enabled: root.selectedImagePath !== ""
                                onClicked: root.selectedImagePath = ""
                                background: Rectangle {
                                    implicitHeight: 30
                                    color: removeImgBtn.hovered ? Theme.danger : Theme.buttonPrimary
                                    border.color: Theme.borderDark
                                    radius: Theme.radiusSmall
                                    Behavior on color { ColorAnimation { duration: 150 } }
                                }
                                contentItem: Text {
                                    text: removeImgBtn.text
                                    color: Theme.textSecondary
                                    font.pixelSize: Theme.fontCaption
                                    font.family: Theme.bodyFontFamily
                                    verticalAlignment: Text.AlignVCenter
                                }
                            }
                        }
                    }
                }
            }

            // ═══════════════════════════════════════════════════════════════
            // SECTION: Atributos Principales
            // ═══════════════════════════════════════════════════════════════
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: statsCol.implicitHeight + Theme.spacingBase * 2
                color: Qt.rgba(0.0, 0.0, 0.0, 0.20)
                border.color: Theme.borderDark
                radius: Theme.radiusMedium

                ColumnLayout {
                    id: statsCol
                    anchors.fill: parent
                    anchors.margins: Theme.spacingBase
                    spacing: Theme.spacingMedium

                    // Section Header
                    Text {
                        text: "Atributos Principales"
                        color: Theme.accentGold
                        font.pixelSize: Theme.fontH3
                        font.bold: true
                        font.family: Theme.titleFontFamily
                    }

                    GridLayout {
                        columns: 2
                        columnSpacing: Theme.spacingBase
                        rowSpacing: Theme.spacingSmall

                        Repeater {
                            model: ["STR", "DEX", "CON", "INT", "WIS", "CHA"]

                            RowLayout {
                                spacing: Theme.spacingSmall

                                // Stat label pill
                                Rectangle {
                                    implicitWidth: 44; implicitHeight: 22
                                    radius: 11
                                    color: Qt.rgba(0.94, 0.75, 0.28, 0.10)
                                    border.color: Theme.accentSecondary
                                    border.width: 1

                                    Text {
                                        anchors.centerIn: parent
                                        text: modelData
                                        color: Theme.accentGold
                                        font.pixelSize: Theme.fontCaption
                                        font.bold: true
                                        font.family: Theme.bodyFontFamily
                                    }
                                }

                                SpinBox {
                                    id: statSpin
                                    from: 1; to: 30; value: 10
                                    objectName: "spin_" + modelData
                                    Layout.fillWidth: true
                                }

                                // Modifier display
                                Text {
                                    property int mod: (typeof formViewModel !== "undefined" && formViewModel) ? formViewModel.getModifier(statSpin.value) : Math.floor((statSpin.value - 10) / 2)
                                    text: "(" + (mod >= 0 ? "+" : "") + mod + ")"
                                    color: mod >= 0 ? Theme.success : Theme.danger
                                    font.pixelSize: Theme.fontBody
                                    font.bold: true
                                    font.family: Theme.bodyFontFamily
                                    Layout.preferredWidth: 36
                                    horizontalAlignment: Text.AlignRight
                                }
                            }
                        }
                    }

                    // Random Roll Button
                    Button {
                        id: randomBtn
                        text: "Generar Stats Aleatorios (4d6 drop lowest)"
                        Layout.fillWidth: true
                        onClicked: {
                            var rolls = rosterModel.generate4d6Stats()
                            var statNames = ["STR", "DEX", "CON", "INT", "WIS", "CHA"]
                            for (var i = 0; i < 6; ++i) {
                                setStatValue(statNames[i], rolls[i])
                            }
                        }
                        background: Rectangle {
                            implicitHeight: 36
                            color: randomBtn.hovered ? Theme.buttonHover : Theme.buttonPrimary
                            border.color: Theme.accentSecondary
                            border.width: 1
                            radius: Theme.radiusSmall
                            Behavior on color { ColorAnimation { duration: 150 } }
                        }
                        contentItem: Text {
                            text: randomBtn.text
                            color: Theme.accentGold
                            font.pixelSize: Theme.fontCaption
                            font.bold: true
                            font.family: Theme.bodyFontFamily
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }
                }
            }

            // ═══════════════════════════════════════════════════════════════
            // SECTION: Competencias (Skills)
            // ═══════════════════════════════════════════════════════════════
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: profsCol.implicitHeight + Theme.spacingBase * 2
                color: Qt.rgba(0.0, 0.0, 0.0, 0.20)
                border.color: Theme.borderDark
                radius: Theme.radiusMedium

                ColumnLayout {
                    id: profsCol
                    anchors.fill: parent
                    anchors.margins: Theme.spacingBase
                    spacing: Theme.spacingSmall

                    // Section Header
                    RowLayout {
                        spacing: Theme.spacingSmall

                        Text {
                            text: "Competencias de Habilidades"
                            color: Theme.accentGold
                            font.pixelSize: Theme.fontH3
                            font.bold: true
                            font.family: Theme.titleFontFamily
                        }

                        Item { Layout.fillWidth: true }

                        Button {
                            id: selectAllBtn
                            text: "Todas"
                            onClicked: setAllProfs(true)
                            background: Rectangle {
                                implicitWidth: 60; implicitHeight: 24
                                color: selectAllBtn.hovered ? Theme.buttonHover : Theme.buttonPrimary
                                border.color: Theme.borderDark
                                radius: Theme.radiusSmall
                                Behavior on color { ColorAnimation { duration: 150 } }
                            }
                            contentItem: Text {
                                text: selectAllBtn.text
                                color: Theme.textSecondary
                                font.pixelSize: Theme.fontMicro
                                font.family: Theme.bodyFontFamily
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }

                        Button {
                            id: clearAllBtn
                            text: "Ninguna"
                            onClicked: setAllProfs(false)
                            background: Rectangle {
                                implicitWidth: 65; implicitHeight: 24
                                color: clearAllBtn.hovered ? Theme.buttonHover : Theme.buttonPrimary
                                border.color: Theme.borderDark
                                radius: Theme.radiusSmall
                                Behavior on color { ColorAnimation { duration: 150 } }
                            }
                            contentItem: Text {
                                text: clearAllBtn.text
                                color: Theme.textSecondary
                                font.pixelSize: Theme.fontMicro
                                font.family: Theme.bodyFontFamily
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }
                    }

                    // 3-column Skills CheckBox Grid
                    GridLayout {
                        columns: 3
                        columnSpacing: Theme.spacingSmall
                        rowSpacing: Theme.spacingTiny
                        Layout.fillWidth: true

                        Repeater {
                            model: [
                                "Athletics", "Acrobatics", "Sleight of Hand", "Stealth",
                                "Arcana", "History", "Investigation", "Nature", "Religion",
                                "Animal Handling", "Insight", "Medicine", "Perception", "Survival",
                                "Deception", "Intimidation", "Performance", "Persuasion"
                            ]

                            CheckBox {
                                id: profCheck
                                text: modelData
                                objectName: "prof_" + modelData
                                Layout.fillWidth: true

                                contentItem: Text {
                                    text: profCheck.text
                                    color: profCheck.checked ? Theme.accentGold : Theme.textSecondary
                                    font.pixelSize: Theme.fontCaption
                                    font.family: Theme.bodyFontFamily
                                    leftPadding: profCheck.indicator.width + Theme.spacingTiny
                                }
                            }
                        }
                    }
                }
            }

            // ── Error Label ──────────────────────────────────────────────
            Text {
                id: errorLabel
                color: Theme.danger
                font.bold: true
                font.pixelSize: Theme.fontBody
                font.family: Theme.bodyFontFamily
                visible: text !== ""
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }
        }
    }

    // ── Footer Action Buttons ────────────────────────────────────────────
    footer: DialogButtonBox {
        background: Rectangle { color: "transparent" }

        Button {
            id: cancelBtn
            text: "Cancelar"
            DialogButtonBox.buttonRole: DialogButtonBox.RejectRole
            onClicked: root.reject()
            background: Rectangle {
                implicitWidth: 110; implicitHeight: 36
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
                verticalAlignment: Text.AlignVCenter
            }
        }

        Button {
            id: submitBtn
            text: root.editingId === "" ? "Crear" : "Actualizar"
            DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole
            onClicked: {
                var statsMap = {
                    "STR": getStatValue("STR"),
                    "DEX": getStatValue("DEX"),
                    "CON": getStatValue("CON"),
                    "INT": getStatValue("INT"),
                    "WIS": getStatValue("WIS"),
                    "CHA": getStatValue("CHA")
                }

                var profs = getSelectedProfs()

                var val = rosterModel.validateFormData(nameField.text, levelSpin.value, classCombo.currentText, profs, statsMap)
                if (!val.isValid) {
                    errorLabel.text = val.errorMessage
                    return
                }

                var charData = {
                    "id": root.editingId,
                    "name": nameField.text,
                    "characterClass": classCombo.currentText,
                    "level": levelSpin.value,
                    "stats": statsMap,
                    "proficiencies": profs,
                    "imagePath": root.selectedImagePath
                }

                if (rosterModel.addOrUpdateCharacter(charData)) {
                    root.accept()
                }
            }
            background: Rectangle {
                implicitWidth: 140; implicitHeight: 36
                color: submitBtn.hovered ? Theme.buttonCtaHover : Theme.buttonCta
                border.color: Theme.accentGold
                border.width: 2
                radius: Theme.radiusSmall
                Behavior on color { ColorAnimation { duration: 150 } }

                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accentGlow
                    visible: submitBtn.hovered
                }
            }
            contentItem: Text {
                text: submitBtn.text
                color: Theme.accentGold
                font.bold: true
                font.family: Theme.bodyFontFamily
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }

    // ── File Dialog ──────────────────────────────────────────────────────
    FileDialog {
        id: fileDialog
        title: "Seleccionar Imagen de Personaje"
        nameFilters: ["Imágenes (*.png *.jpg *.jpeg *.gif *.bmp)"]
        onAccepted: {
            root.selectedImagePath = fileDialog.selectedFile.toString()
        }
    }

    // ── Helper Functions ─────────────────────────────────────────────────
    function loadCharacter(id) {
        root.editingId = id
        errorLabel.text = ""
        if (id === "") {
            nameField.text = ""
            classCombo.currentIndex = 0
            levelSpin.value = 1
            root.selectedImagePath = ""
            for (var s in ["STR", "DEX", "CON", "INT", "WIS", "CHA"]) {
                setStatValue(s, 10)
            }
            setAllProfs(false)
        } else {
            var data = rosterModel.getCharacterData(id)
            nameField.text = data.name
            var classes = (typeof formViewModel !== "undefined" && formViewModel && formViewModel.dndClasses) ? formViewModel.dndClasses : []
            classCombo.currentIndex = classes.indexOf(data.characterClass)
            levelSpin.value = data.level
            root.selectedImagePath = data.imagePath ? data.imagePath : ""

            for (var statKey in data.stats) {
                setStatValue(statKey, data.stats[statKey])
            }
            setAllProfs(false)
            for (var i = 0; i < data.proficiencies.length; ++i) {
                setProfChecked(data.proficiencies[i], true)
            }
        }
    }

    function getStatValue(statName) {
        var obj = findChildObj("spin_" + statName)
        return obj ? obj.value : 10
    }

    function setStatValue(statName, val) {
        var obj = findChildObj("spin_" + statName)
        if (obj) obj.value = val
    }

    function setProfChecked(skillName, checked) {
        var obj = findChildObj("prof_" + skillName)
        if (obj) obj.checked = checked
    }

    function setAllProfs(checked) {
        var skills = ["Athletics", "Acrobatics", "Sleight of Hand", "Stealth",
                      "Arcana", "History", "Investigation", "Nature", "Religion",
                      "Animal Handling", "Insight", "Medicine", "Perception", "Survival",
                      "Deception", "Intimidation", "Performance", "Persuasion"]
        for (var i = 0; i < skills.length; ++i) {
            setProfChecked(skills[i], checked)
        }
    }

    function getSelectedProfs() {
        var list = []
        var skills = ["Athletics", "Acrobatics", "Sleight of Hand", "Stealth",
                      "Arcana", "History", "Investigation", "Nature", "Religion",
                      "Animal Handling", "Insight", "Medicine", "Perception", "Survival",
                      "Deception", "Intimidation", "Performance", "Persuasion"]
        for (var i = 0; i < skills.length; ++i) {
            var obj = findChildObj("prof_" + skills[i])
            if (obj && obj.checked) list.push(skills[i])
        }
        return list
    }

    function findChildObj(objName) {
        return findChildRecursive(root.contentItem, objName)
    }

    function findChildRecursive(parentItem, objName) {
        if (!parentItem) return null
        if (parentItem.objectName === objName) return parentItem
        for (var i = 0; i < parentItem.children.length; ++i) {
            var res = findChildRecursive(parentItem.children[i], objName)
            if (res) return res
        }
        return null
    }
}
