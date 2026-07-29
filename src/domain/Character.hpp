#ifndef CHARACTER_HPP
#define CHARACTER_HPP

/**
 * @file Character.hpp
 * @brief Represents a D&D 5e character entity with stats, proficiencies, level, and roll calculation capabilities.
 */

#include <string>
#include <vector>
#include <map>
#include <optional>
#include "DnD5eRules.hpp"

/**
 * @struct CharacterValidationResult
 * @brief Holds the validation status and error message for character data validation.
 */
struct CharacterValidationResult {
    bool isValid{false};        ///< True if character data satisfies all constraints.
    std::string errorMessage;   ///< Descriptive error message if validation fails.
};

/**
 * @class Character
 * @brief Core domain model representing a Dungeons & Dragons 5th Edition character.
 *
 * Contains character attributes (name, class, level, stats, proficiencies, avatar path)
 * and provides methods to modify attributes, calculate roll totals, and validate data invariants.
 * Completely framework-agnostic (pure C++20 standard library).
 */
class Character {
public:
    /**
     * @brief Constructs a default character ("Nuevo Personaje", Level 1 Fighter, all stats = 10).
     */
    Character();

    /**
     * @brief Constructs a Character with explicit parameters.
     * @param name Character name.
     * @param stats Map of stat names ("STR", "DEX", etc.) to values (1-30).
     * @param characterClass D&D 5e class name (default: "Fighter").
     * @param proficiencies List of proficient skill names.
     * @param imagePath Optional path to local avatar image file.
     * @param id Optional unique identifier (generated via UUID v4 if omitted).
     * @param level Character level (1-30, default: 1).
     * @throws std::invalid_argument If level, stats, or class are invalid.
     */
    Character(
        std::string name,
        std::map<std::string, int> stats,
        std::string characterClass = "Fighter",
        std::vector<std::string> proficiencies = {},
        std::optional<std::string> imagePath = std::nullopt,
        std::optional<std::string> id = std::nullopt,
        int level = 1
    );

    /** @brief Returns the unique identifier of the character. */
    const std::string& getId() const { return m_id; }

    /** @brief Returns the character's display name. */
    const std::string& getName() const { return m_name; }

    /** @brief Sets the character's display name. */
    void setName(const std::string& name) { m_name = name; }

    /** @brief Returns the character level (1-30). */
    int getLevel() const { return m_level; }

    /**
     * @brief Sets the character level.
     * @param level Level value (must be between 1 and 30).
     * @throws std::invalid_argument If level is outside [1, 30].
     */
    void setLevel(int level);

    /** @brief Returns the normalized character class name. */
    const std::string& getCharacterClass() const { return m_characterClass; }

    /**
     * @brief Sets and normalizes the character class.
     * @param characterClass Class name (e.g. "Fighter", "Wizard").
     * @throws std::invalid_argument If character class is not a recognized D&D 5e class.
     */
    void setCharacterClass(const std::string& characterClass);

    /** @brief Returns the avatar image file path, if set. */
    std::optional<std::string> getImagePath() const { return m_imagePath; }

    /** @brief Sets or clears the avatar image file path. */
    void setImagePath(const std::optional<std::string>& path) { m_imagePath = path; }

    /**
     * @brief Retrieves the raw score for a specific ability stat.
     * @param stat Ability stat name ("STR", "DEX", "CON", "INT", "WIS", "CHA").
     * @return Stat value (1-30).
     * @throws std::invalid_argument If stat name is invalid.
     */
    int getStat(const std::string& stat) const;

    /**
     * @brief Sets the raw score for a specific ability stat.
     * @param stat Ability stat name.
     * @param value Stat value (1-30).
     * @throws std::invalid_argument If stat name or value is invalid.
     */
    void setStat(const std::string& stat, int value);

    /** @brief Returns a reference to all six ability stats. */
    const std::map<std::string, int>& getAllStats() const { return m_stats; }

    /** @brief Calculates and returns all ability modifiers derived from stat scores. */
    std::map<std::string, int> getAllModifiers() const;

    /**
     * @brief Calculates the ability modifier for a given stat.
     * @param stat Ability stat name.
     * @return Calculated modifier (e.g., score 16 -> +3).
     */
    int getModifier(const std::string& stat) const;

    /** @brief Returns the list of skill proficiencies mastered by this character. */
    const std::vector<std::string>& getProficiencies() const { return m_proficiencies; }

    /** @brief Replaces the list of skill proficiencies. */
    void setProficiencies(const std::vector<std::string>& profs) { m_proficiencies = profs; }

    /** @brief Checks if the character is proficient in the specified skill. */
    bool hasProficiency(const std::string& skill) const;

    /**
     * @brief Computes total result for a d20 roll against a skill or stat check.
     * @param diceResult Raw value rolled on d20 (1-20).
     * @param skillOrStat Name of skill (e.g., "Athletics") or stat (e.g., "STR").
     * @param useExpertise If true and class is Rogue/Bard with proficiency, double proficiency bonus.
     * @return RollResult containing breakdown of modifier, proficiency, expertise, and grand total.
     */
    RollResult calculateRollTotal(int diceResult, const std::string& skillOrStat, bool useExpertise = false) const;

    /**
     * @brief Validates character data parameters without throwing exceptions.
     * @param name Character name.
     * @param stats Map of stats.
     * @param characterClass Class name.
     * @param proficiencies Skill proficiencies list.
     * @param level Character level.
     * @return CharacterValidationResult indicating validity and error details.
     */
    static CharacterValidationResult validate(
        const std::string& name,
        const std::map<std::string, int>& stats,
        const std::string& characterClass = "Fighter",
        const std::vector<std::string>& proficiencies = {},
        int level = 1
    );

private:
    std::string m_id;                               ///< Unique UUID v4 string.
    std::string m_name;                             ///< Character display name.
    int m_level{1};                                 ///< Level (1-30).
    std::string m_characterClass{"Fighter"};        ///< Normalized D&D class.
    std::optional<std::string> m_imagePath;         ///< Optional local file path for avatar.
    std::map<std::string, int> m_stats;             ///< Ability score map (STR, DEX, etc.).
    std::vector<std::string> m_proficiencies;      ///< List of proficient skill names.

    /**
     * @brief Generates a random RFC 4122 compliant UUID v4 string.
     * @return UUID string formatted as "xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx".
     */
    static std::string generateUUID();
};

#endif // CHARACTER_HPP
