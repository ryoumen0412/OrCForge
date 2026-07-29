# OrCForge — D&D 5e Character Manager (Qt 6 / C++20)

OrCForge is a desktop application designed for Dungeons & Dragons 5th Edition players and Dungeon Masters. It provides a graphical user interface for managing character sheets, calculating skill checks, rolling dice, and exporting or importing character rosters.

---

## User Guide & Installation

No programming experience is required to install and use OrCForge.

### Windows Setup

1. **Download**: Obtain the latest release package (`OrCForge-Windows.zip`) from the Releases page.
2. **Extract**: Unzip the archive to your preferred directory (e.g., `C:\Games\OrCForge`).
3. **Launch**: Double-click `OrCForge.exe` to execute the application.
   > *Note*: If Windows SmartScreen displays a warning, select **More Info** → **Run Anyway**.
4. **Data Storage**: Character sheets and local assets are saved in `%LOCALAPPDATA%\OrCForge`.

---

### Linux Setup

#### Option A: Running Pre-built AppImage / Binary

1. Download `OrCForge-Linux.AppImage` (or the executable binary).

2. Open a terminal in the target directory and run:

   ```bash
   chmod +x OrCForge-Linux.AppImage
   ./OrCForge-Linux.AppImage
   ```

#### Option B: Installing Dependencies (Ubuntu / Debian / Arch / Fedora)

If running directly from source dependencies on Linux, install Qt 6 runtime libraries:

- **Ubuntu / Debian**:

  ```bash
  sudo apt update && sudo apt install qt6-base-dev qt6-declarative-dev libsqlite3-dev
  ```

- **Arch Linux**:

  ```bash
  sudo pacman -S qt6-base qt6-declarative sqlite
  ```

- **Fedora**:

  ```bash
  sudo dnf install qt6-qtbase-devel qt6-qtdeclarative-devel sqlite-devel
  ```

Then execute `./OrCForge` directly.

---

### Application Usage

- **Character Creation**: Select **"+ Crear Personaje"** in the top navigation bar. Enter the character's details (Name, Class, Level, Ability Scores, and Skill Proficiencies) and assign an optional portrait.
- **Dice Rolling**: Click the **d20 icon** on any character card to open the D&D 5e Roll Calculator. Enter a physical d20 result and select a check type to compute total scores with proficiency and modifier calculations.
- **Export Roster**: Select **"Exportar"** to generate a portable `.json` file containing character data and embedded avatar images.
- **Import Roster**: Select **"Importar"** to load existing `.json` character exports.

---

## Developer Guide

OrCForge is implemented in **C++20** and **Qt 6 (QML)**, adhering to a decoupled **Model-View-ViewModel (MVVM)** design pattern.

### Architecture Overview

```text
┌─────────────────────────────────────────────────────────┐
│                    QML User Interface                   │
│   (main.qml, CharacterGrid, CharacterCard, Dialogs)     │
└────────────────────────────┬────────────────────────────┘
                             │ QML Property Bindings / Slots
┌────────────────────────────▼────────────────────────────┐
│                    ViewModel Layer                      │
│   (CharacterRosterViewModel, CharacterFormViewModel)    │
└──────────────┬────────────────────────────┬─────────────┘
               │ Calls Repository           │ Calls Rules
┌──────────────▼─────────────┐┌─────────────▼─────────────┐
│     Persistence Layer      ││       Domain Layer        │
│    (SQLiteRepository,      ││   (Character entity,      │
│    Base64JsonExporter)     ││    DnD5eRules engine)     │
└────────────────────────────┘└───────────────────────────┘
```

- **Domain Layer (`src/domain/`)**: Standard C++20 business logic (`Character`, `DnD5eRules`). Free of Qt dependencies to ensure test portability.
- **Persistence Layer (`src/persistence/`)**: Embedded SQLite data storage (`QSqlDatabase`) and JSON export/import utilities.
- **Utility Layer (`src/utils/`)**: OS-independent path management (`PathUtils`) and image processing/Base64 serialization (`ImageUtils`).
- **ViewModel Layer (`src/viewmodels/`)**: `QAbstractListModel` adapters exposing domain objects to QML.
- **UI Layer (`qml/`)**: QML components and theme token definitions (`Theme.qml`).

---

### Development Prerequisites

- **C++ Compiler**: C++20 compliant compiler (GCC 11+, Clang 13+, MSVC 2019+)
- **CMake**: Version 3.22 or higher
- **Qt Framework**: Qt 6.0+ (`Core`, `Gui`, `Quick`, `Qml`, `Sql`)
- **SQLite3**: System SQLite development headers
- **GoogleTest**: Fetched via CMake `FetchContent` if not present on the host system.

---

### Building from Source

#### 1. Configure CMake

```bash
cmake -B build -DBUILD_TESTS=ON
```

#### 2. Compile

```bash
cmake --build build -j$(nproc)
```

#### 3. Execute Application

```bash
./build/OrCForge
```

#### 4. Execute Test Suite

```bash
./build/tests/OrCForgeTests
```

---

### Technical JSON Export Schema

Character rosters are serialized using the following JSON schema:

```json
{
  "uuid-string": {
    "id": "uuid-string",
    "name": "Thorin Oakenshield",
    "level": 5,
    "character_class": "Fighter",
    "proficiencies": ["Athletics", "Perception"],
    "image_path": "/path/to/local/image.png",
    "image_base64": "iVBORw0KGgoAAAANSUhEUgAA...",
    "stats": {
      "STR": 16,
      "DEX": 14,
      "CON": 14,
      "INT": 10,
      "WIS": 12,
      "CHA": 8
    },
    "modifiers": {
      "STR": 3,
      "DEX": 2,
      "CON": 2,
      "INT": 0,
      "WIS": 1,
      "CHA": -1
    }
  }
}
```

---

## License

Distributed under the MIT License. See `LICENSE` for more information.
