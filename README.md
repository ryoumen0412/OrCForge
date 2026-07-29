# OrCForge — D&D 5e Character Manager (Qt 6 / C++20)

**OrCForge** is a modern, high-performance desktop application for managing Dungeons & Dragons 5th Edition character sheets, rolling ability checks, and exporting/importing character data. Built with C++20 and Qt 6 (QML), it combines clean software architecture with a sleek, glassmorphic dark-fantasy UI.

---

## Features

- **Character Roster Management**: Create, edit, inspect, and delete D&D 5e characters.
- **D&D 5e Rules Engine**: Automatic calculation of ability modifiers, proficiency bonuses based on character level (1–30), and class expertise doubling (Rogue / Bard).
- **Dice Rolling Simulator**: Built-in d20 roll calculator for skill checks and ability checks. Includes 4d6-drop-lowest stat generation.
- **SQLite Persistence**: Embedded SQLite storage with automatic schema management and foreign key constraints.
- **Base64 JSON Import & Export**: Export character rosters to portable JSON files with embedded Base64 avatar images.
- **Custom Character Avatars**: Upload local image files (.png, .jpg, .gif, .bmp) cached locally in app data directories.
- **Modern MVVM Architecture**: Pure C++ domain logic completely decoupled from Qt/QML UI layers.

---

## Architecture Overview

OrCForge follows a clean, decoupled Model-View-ViewModel (MVVM) pattern:

```
┌─────────────────────────────────────────────────────────┐
│                    QML User Interface                   │
│   (main.qml, CharacterGrid, CharacterCard, Dialogs)    │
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
│    Base64JsonExporter)     ││    DnD5eRules engine)    │
└────────────────────────────┘└───────────────────────────┘
```

- **Domain Layer (`src/domain/`)**: Pure standard C++20 business logic (`Character`, `DnD5eRules`). No Qt framework dependencies, enabling 100% portable unit testing.
- **Persistence Layer (`src/persistence/`)**: SQLite storage using `QSqlDatabase` with transaction safety and JSON export/import utilities.
- **Utility Layer (`src/utils/`)**: OS-agnostic path management (`PathUtils`) and image format handling/Base64 encoding (`ImageUtils`).
- **ViewModel Layer (`src/viewmodels/`)**: `QAbstractListModel` implementations exposing domain models safely to QML.
- **UI Layer (`qml/`)**: Declarative QML views, glassmorphic components, and centralized dark theme tokens (`Theme.qml`).

---

## Prerequisites

- **C++ Compiler**: Supporting C++20 (GCC 11+, Clang 13+, MSVC 2019+)
- **CMake**: Version 3.22 or higher
- **Qt Framework**: Qt 6.0+ (Components: `Core`, `Gui`, `Quick`, `Qml`, `Sql`)
- **SQLite3**: System SQLite development library
- **GoogleTest** *(Optional)*: Automatically fetched via CMake `FetchContent` if not found locally.

---

## Building and Running

### 1. Configure CMake
```bash
cmake -B build -DBUILD_TESTS=ON
```

### 2. Compile Project
```bash
cmake --build build -j$(nproc)
```

### 3. Run Application
```bash
./build/OrCForge
```

### 4. Run Test Suite
```bash
cd build && ctest --output-on-failure
```

---

## JSON Export Format

Exported character files use the following JSON schema format:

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
