#ifndef CHARACTERROSTERVIEWMODEL_HPP
#define CHARACTERROSTERVIEWMODEL_HPP

/**
 * @file CharacterRosterViewModel.hpp
 * @brief ViewModel bridging SQLite persistence repository to QML views via QAbstractListModel.
 */

#include <QAbstractListModel>
#include <QVariantMap>
#include <memory>
#include "../persistence/SQLiteRepository.hpp"

/**
 * @class CharacterRosterViewModel
 * @brief Main list model exposing character roster entities to QML list and grid views.
 *
 * Implements QAbstractListModel with custom data roles for QML delegate access.
 * Exposes Q_INVOKABLE controller methods for creating/updating characters, deleting, clearing,
 * executing dice rolls, exporting/importing JSON files, and generating 4d6 stat spreads.
 */
class CharacterRosterViewModel : public QAbstractListModel {
    Q_OBJECT
    /** @property count Total number of characters currently loaded in the model. */
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    /**
     * @enum CharacterRoles
     * @brief Custom data roles exposed to QML view delegates.
     */
    enum CharacterRoles {
        IdRole = Qt::UserRole + 1,  ///< Character UUID string ("id").
        NameRole,                    ///< Character name ("name").
        LevelRole,                   ///< Character level int ("level").
        ClassRole,                   ///< Character class string ("characterClass").
        ImagePathRole,               ///< File URL for local avatar image ("imagePath").
        StatsRole,                   ///< QVariantMap of ability stats ("stats").
        ModifiersRole,               ///< QVariantMap of ability modifiers ("modifiers").
        ProficienciesRole            ///< QStringList of skill proficiencies ("proficiencies").
    };

    /**
     * @brief Constructs the ViewModel and automatically loads characters from database.
     * @param parent Optional parent QObject.
     */
    explicit CharacterRosterViewModel(QObject* parent = nullptr);

    /** @brief Default destructor. */
    ~CharacterRosterViewModel() override = default;

    /** @brief Returns total rows in the list model. */
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    /** @brief Returns data for a specific model index and role. */
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    /** @brief Maps integer roles to QByteArray role names used in QML delegates. */
    QHash<int, QByteArray> roleNames() const override;

    /** @brief Returns total character count. */
    int count() const { return static_cast<int>(m_characters.size()); }

    /**
     * @brief Reloads all character records from SQLite repository and resets the model.
     */
    Q_INVOKABLE void loadCharacters();

    /**
     * @brief Saves a new character or updates an existing character from a QML data map.
     * @param charData Map containing fields: id, name, characterClass, level, stats, proficiencies, imagePath.
     * @return True if save succeeded.
     */
    Q_INVOKABLE bool addOrUpdateCharacter(const QVariantMap& charData);

    /**
     * @brief Deletes a character by UUID from database and refreshes model.
     * @param id Character UUID string.
     * @return True if deletion succeeded.
     */
    Q_INVOKABLE bool deleteCharacter(const QString& id);

    /**
     * @brief Clears all characters from the database and resets model.
     * @return True if clear succeeded.
     */
    Q_INVOKABLE bool clearAll();

    /**
     * @brief Exports all loaded characters to a Base64-embedded JSON file.
     * @param filePath Destination file path string (file:// or local path).
     * @return True if export succeeded.
     */
    Q_INVOKABLE bool exportCharacters(const QString& filePath);

    /**
     * @brief Imports characters from a JSON file into repository and reloads model.
     * @param filePath Source JSON file path string (file:// or local path).
     * @return True if import succeeded.
     */
    Q_INVOKABLE bool importCharacters(const QString& filePath);

    /**
     * @brief Calculates d20 roll results for a character.
     * @param id Character UUID string.
     * @param diceResult Raw d20 roll value (1-20).
     * @param skillOrStat Name of skill or stat checked.
     * @param useExpertise Apply double proficiency for Rogue/Bard expertise skills.
     * @return QVariantMap containing detailed roll breakdown (total, modifier, proficiency, etc.).
     */
    Q_INVOKABLE QVariantMap calculateRoll(const QString& id, int diceResult, const QString& skillOrStat, bool useExpertise);

    /**
     * @brief Executes a multi-dice roll with random generation for a character.
     * @param id Character UUID string.
     * @param skillOrStat Name of skill or stat checked.
     * @param diceType Dice type string ("d4", "d6", "d8", "d10", "d20", "d100").
     * @param diceCount Number of dice to roll (1-10).
     * @param useExpertise Apply double proficiency for Rogue/Bard expertise skills.
     * @return QVariantMap containing detailed roll breakdown (rawRolls, diceSum, total, modifiers, etc.).
     */
    Q_INVOKABLE QVariantMap executeMultiRoll(const QString& id, const QString& skillOrStat, const QString& diceType, int diceCount, bool useExpertise);

    /**
     * @brief Fetches character details as a QVariantMap for populating edit form dialogs.
     * @param id Character UUID string.
     * @return QVariantMap of character attributes.
     */
    Q_INVOKABLE QVariantMap getCharacterData(const QString& id);

    /**
     * @brief Generates 6 random stat values using 4d6-drop-lowest rule.
     * @return QVariantList of 6 integers (3-18).
     */
    Q_INVOKABLE QVariantList generate4d6Stats();

    /**
     * @brief Validates form data prior to submitting character creation or update.
     * @param name Character name.
     * @param level Level (1-30).
     * @param charClass Class name.
     * @param profs Proficiencies list.
     * @param stats Stats map.
     * @return QVariantMap with boolean "isValid" and string "errorMessage".
     */
    Q_INVOKABLE QVariantMap validateFormData(const QString& name, int level, const QString& charClass, const QVariantList& profs, const QVariantMap& stats);

signals:
    /** @brief Emitted when total character count changes. */
    void countChanged();

    /** @brief Emitted to display a user-facing status message in the QML status bar. */
    void statusMessage(const QString& message);

private:
    SQLiteRepository m_repository;          ///< SQLite database storage repository.
    std::vector<Character> m_characters;     ///< In-memory list of currently loaded characters.
};

#endif // CHARACTERROSTERVIEWMODEL_HPP
