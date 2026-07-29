find_package(GTest QUIET)

if(GTest_FOUND)
    message(STATUS "GoogleTest found via find_package")
else()
    message(STATUS "FetchContent GoogleTest...")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

include(GoogleTest)

add_executable(OrCForgeTests
    test_character.cpp
    test_rules.cpp
    test_persistence.cpp
    ../src/domain/Character.cpp
    ../src/domain/DnD5eRules.cpp
    ../src/persistence/SQLiteRepository.cpp
    ../src/persistence/Base64JsonExporter.cpp
    ../src/utils/PathUtils.cpp
    ../src/utils/ImageUtils.cpp
)

target_include_directories(OrCForgeTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
    ${SQLite3_INCLUDE_DIRS}
)

target_link_libraries(OrCForgeTests PRIVATE
    GTest::gtest_main
    Qt6::Core
    Qt6::Gui
    Qt6::Sql
    SQLite3::SQLite3
)

gtest_discover_tests(OrCForgeTests)
