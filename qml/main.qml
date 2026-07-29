import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import "components"
import "dialogs"
import "."

/**
 * @doc main.qml
 * @brief Primary ApplicationWindow for OrCForge.
 *
 * Assembles the Obsidian & Gold Arcana layout: campfire background with dark
 * vignette overlay, top HeaderBar, glassmorphic CharacterGrid container with
 * gold accent highlights, status bar, file dialogs, roll calculator, and dialogs.
 */
ApplicationWindow {
    id: window
    width: 1280
    height: 800
    minimumWidth: 1000
    minimumHeight: 700
    visible: true
    title: "OrCForge - Gestor de Personajes D&D 5e (C++ Edition)"
    color: Theme.background

    // ── Background Layer ─────────────────────────────────────────────────
    // Campfire background image with reduced opacity
    Image {
        id: bgImage
        anchors.fill: parent
        source: applicationDirUrl + "/assets/background.png"
        fillMode: Image.PreserveAspectCrop
        opacity: 0.60
    }

    // Dark vignette overlay for contrast and depth
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.rgba(0.05, 0.04, 0.03, 0.90) }
            GradientStop { position: 0.4; color: Qt.rgba(0.05, 0.04, 0.03, 0.60) }
            GradientStop { position: 0.8; color: Qt.rgba(0.05, 0.04, 0.03, 0.70) }
            GradientStop { position: 1.0; color: Qt.rgba(0.05, 0.04, 0.03, 0.95) }
        }
    }

    // ── Main Content ─────────────────────────────────────────────────────
    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        HeaderBar {
            Layout.fillWidth: true
            onNewCharacterRequested: formDialog.openForNew()
            onImportRequested: importFileDialog.open()
            onExportRequested: exportFileDialog.open()
            onReloadRequested: rosterModel.loadCharacters()
        }

        // Gold accent separator line below header
        Rectangle {
            Layout.fillWidth: true
            height: 1
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0.0; color: "transparent" }
                GradientStop { position: 0.2; color: Theme.accentSecondary }
                GradientStop { position: 0.5; color: Theme.accentGold }
                GradientStop { position: 0.8; color: Theme.accentSecondary }
                GradientStop { position: 1.0; color: "transparent" }
            }
        }

        // ── Glassmorphic Grid Container ──────────────────────────────────
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: Theme.spacingLarge

            // Outer glassmorphic container
            Rectangle {
                id: gridContainer
                anchors.fill: parent
                color: Theme.gridContainerBg
                radius: Theme.radiusMedium
                border.color: Theme.borderDark
                border.width: 1

                // Subtle gold top-edge highlight
                Rectangle {
                    anchors.top: parent.top
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.topMargin: -1
                    anchors.leftMargin: parent.radius + 20
                    anchors.rightMargin: parent.radius + 20
                    height: 1
                    color: Qt.rgba(0.94, 0.75, 0.28, 0.30)
                }

                EmptyState {
                    anchors.fill: parent
                    visible: (typeof rosterModel !== "undefined" && rosterModel) ? rosterModel.count === 0 : true
                    onCreateRequested: formDialog.openForNew()
                }

                CharacterGrid {
                    anchors.fill: parent
                    visible: (typeof rosterModel !== "undefined" && rosterModel) ? rosterModel.count > 0 : false
                    onEditRequested: (id) => formDialog.openForEdit(id)
                    onDeleteRequested: (id) => {
                        confirmDeleteDialog.targetId = id
                        confirmDeleteDialog.message = "¿Estás seguro de que quieres eliminar este personaje?"
                        confirmDeleteDialog.open()
                    }
                    onRollRequested: (id, name, charClass) => {
                        rollModal.characterId = id
                        rollModal.characterName = name
                        rollModal.characterClass = charClass
                        rollModal.open()
                    }
                }
            }
        }

        // ── Status Bar ───────────────────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: 30
            color: Theme.surfaceDark
            border.color: Theme.borderDark
            border.width: 1

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Theme.spacingBase
                anchors.rightMargin: Theme.spacingBase
                spacing: Theme.spacingSmall

                // Gold status dot
                Rectangle {
                    width: 6; height: 6
                    radius: 3
                    color: Theme.success
                    Layout.alignment: Qt.AlignVCenter
                }

                Text {
                    id: statusText
                    text: "Listo - OrCForge C++ cargado correctamente"
                    color: Theme.textDim
                    font.pixelSize: Theme.fontCaption
                    font.family: Theme.bodyFontFamily
                    Layout.alignment: Qt.AlignVCenter
                }

                Item { Layout.fillWidth: true }

                Text {
                    text: {
                        var c = (typeof rosterModel !== "undefined" && rosterModel) ? rosterModel.count : 0
                        return c + (c === 1 ? " personaje" : " personajes")
                    }
                    color: Theme.textDim
                    font.pixelSize: Theme.fontCaption
                    font.family: Theme.bodyFontFamily
                    Layout.alignment: Qt.AlignVCenter
                }
            }
        }
    }

    // ── Signal Connections ────────────────────────────────────────────────
    Connections {
        target: rosterModel
        function onStatusMessage(msg) {
            statusText.text = msg
        }
    }

    // ── Dialogs & Modals ─────────────────────────────────────────────────
    CharacterFormDialog {
        id: formDialog

        function openForNew() {
            loadCharacter("")
            open()
        }
        function openForEdit(id) {
            loadCharacter(id)
            open()
        }
    }

    RollCalculatorModal {
        id: rollModal
    }

    AboutDialog {
        id: aboutDialog
    }

    ConfirmDialog {
        id: confirmDeleteDialog
        property string targetId: ""
        onConfirmed: {
            if (targetId !== "") {
                rosterModel.deleteCharacter(targetId)
                targetId = ""
            }
        }
    }

    FileDialog {
        id: exportFileDialog
        title: "Exportar Personajes"
        fileMode: FileDialog.SaveFile
        nameFilters: ["Archivos JSON (*.json)"]
        selectedNameFilter.index: 0
        currentFolder: applicationDirUrl
        onAccepted: {
            rosterModel.exportCharacters(selectedFile.toString())
        }
    }

    FileDialog {
        id: importFileDialog
        title: "Importar Personajes"
        fileMode: FileDialog.OpenFile
        nameFilters: ["Archivos JSON (*.json)"]
        currentFolder: applicationDirUrl
        onAccepted: {
            rosterModel.importCharacters(selectedFile.toString())
        }
    }
}
