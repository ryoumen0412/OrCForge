cmake_minimum_required(VERSION 3.22)
project(OrCForge VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml Sql)
find_package(SQLite3 REQUIRED)

set(SOURCES
    src/main.cpp
    src/domain/Character.cpp
    src/domain/DnD5eRules.cpp
    src/persistence/SQLiteRepository.cpp
    src/persistence/Base64JsonExporter.cpp
    src/utils/PathUtils.cpp
    src/utils/ImageUtils.cpp
    src/viewmodels/CharacterRosterViewModel.cpp
    src/viewmodels/CharacterFormViewModel.cpp
)

set(HEADERS
    src/domain/Character.hpp
    src/domain/DnD5eRules.hpp
    src/persistence/SQLiteRepository.hpp
    src/persistence/Base64JsonExporter.hpp
    src/utils/PathUtils.hpp
    src/utils/ImageUtils.hpp
    src/viewmodels/CharacterRosterViewModel.hpp
    src/viewmodels/CharacterFormViewModel.hpp
)

qt_add_executable(OrCForge
    ${SOURCES}
    ${HEADERS}
    resources.qrc
)

target_include_directories(OrCForge PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${SQLite3_INCLUDE_DIRS}
)

target_link_libraries(OrCForge PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::Qml
    Qt6::Sql
    SQLite3::SQLite3
)

# Copy assets to binary directory on build
add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:OrCForge>/assets
)

# Optional testing
option(BUILD_TESTS "Build GoogleTest suite" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
