#ifndef PATHUTILS_HPP
#define PATHUTILS_HPP

/**
 * @file PathUtils.hpp
 * @brief Helper utility for locating and creating platform-appropriate application data directories.
 */

#include <string>

/**
 * @class PathUtils
 * @brief Provides static methods to resolve storage paths for SQLite databases and character avatar images.
 *
 * Utilizes Qt's QStandardPaths::AppDataLocation to ensure proper cross-platform path resolution
 * across Linux, Windows, and macOS systems.
 */
class PathUtils {
public:
    /**
     * @brief Resolves the root application data directory path (creates "data/" if absent).
     * @return Absolute file path string to the data directory.
     */
    static std::string getDataDirectory();

    /**
     * @brief Resolves the directory path for cached character avatar images (creates "character_images/" if absent).
     * @return Absolute file path string to the character images directory.
     */
    static std::string getImagesDirectory();

    /**
     * @brief Resolves the absolute file path for the SQLite database file (`orcforge.db`).
     * @return Absolute file path string to the database file.
     */
    static std::string getDatabasePath();

    /**
     * @brief Ensures all required application storage directories exist on disk.
     */
    static void ensureDirectoriesExist();
};

#endif // PATHUTILS_HPP
