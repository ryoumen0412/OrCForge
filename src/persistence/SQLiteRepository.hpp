#ifndef SQLITEREPOSITORY_HPP
#define SQLITEREPOSITORY_HPP

/**
 * @file SQLiteRepository.hpp
 * @brief Thread-safe SQLite persistence repository for storing and querying Character entities.
 */

#include <vector>
#include <optional>
#include <mutex>
#include "../domain/Character.hpp"

/**
 * @class SQLiteRepository
 * @brief Handles database transactions, table creation, and CRUD operations for characters.
 *
 * Uses Qt's QSqlDatabase driver with a unique connection identifier per instance.
 * Thread-safety is enforced via internal std::mutex synchronization across public operations.
 * Enables SQLite foreign keys (PRAGMA foreign_keys = ON) to guarantee ON DELETE CASCADE integrity.
 */
class SQLiteRepository {
public:
    /**
     * @brief Constructs the repository and initializes the SQLite database.
     * @param dbPath Path to SQLite database file. If empty, defaults to PathUtils::getDatabasePath().
     */
    SQLiteRepository(const std::string& dbPath = "");

    /**
     * @brief Destructor. Closes open connections and removes the connection from QSqlDatabase.
     */
    ~SQLiteRepository();

    /**
     * @brief Inserts or updates (upserts) a Character entity in the database.
     * @param character Character object to persist.
     * @return True if saved successfully within a database transaction, false on error.
     */
    bool saveCharacter(const Character& character);

    /**
     * @brief Loads a single character by UUID.
     * @param id Unique character UUID.
     * @return std::optional containing the Character if found, std::nullopt otherwise.
     */
    std::optional<Character> loadCharacter(const std::string& id);

    /**
     * @brief Retrieves all characters stored in the database.
     * @return Vector of all loaded Character entities.
     */
    std::vector<Character> loadAllCharacters();

    /**
     * @brief Deletes a character and associated avatar file and proficiencies.
     * @param id Unique character UUID.
     * @return True if successfully deleted.
     */
    bool deleteCharacter(const std::string& id);

    /**
     * @brief Clears all characters and proficiencies from the database.
     * @return True if atomic deletion succeeded.
     */
    bool clearAll();

    /**
     * @brief Counts total characters currently persisted.
     * @return Total integer count.
     */
    int count() const;

private:
    std::string m_dbPath;            ///< Absolute file path to SQLite database.
    std::string m_connectionName;    ///< Unique connection identifier string.
    bool m_initialized{false};       ///< Flag preventing double-initialization.
    mutable std::mutex m_mutex;      ///< Thread serialization lock.

    /**
     * @brief Internal helper to open database connection and enable foreign keys.
     * @return True on success.
     */
    bool initDatabase();

    /**
     * @brief Executes DDL SQL statements to create `characters` and `character_proficiencies` tables.
     */
    void setupSchema();
};

#endif // SQLITEREPOSITORY_HPP
