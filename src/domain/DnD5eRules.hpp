#ifndef DND5ERULES_HPP
#define DND5ERULES_HPP

/**
 * @file DnD5eRules.hpp
 * @brief Dungeons & Dragons 5th Edition rules mechanics calculation engine.
 */

#include <string>
#include <vector>
#include <map>
#include <string_view>

/**
 * @struct RollResult
 * @brief Detailed itemized breakdown of a d20 skill or ability check roll calculation.
 */
struct RollResult {
    int diceResult{0};          ///< Raw d20 roll result (1-20).
    int statModifier{0};        ///< Derived stat modifier (e.g. +3 for STR 16).
    int proficiencyBonus{0};    ///< Level-based proficiency bonus (+2 to +6).
    int expertiseBonus{0};      ///< Additional expertise bonus if applicable (Rogue/Bard).
    int total{0};               ///< Grand total calculation (diceResult + modifier + proficiency + expertise).
    std::string baseStat;       ///< Base ability stat used ("STR", "DEX", etc.).
    bool isSkill{false};        ///< True if roll was for a skill check, false for direct ability stat check.
    bool hasProficiency{false}; ///< True if character possessed proficiency in the skill.
    std::string characterName;  ///< Name of character executing the roll.
    std::string skillUsed;      ///< Name of skill or stat checked.
};

/**
 * @struct MultiRollResult
 * @brief Detailed breakdown of a multi-dice roll with modifiers and bonuses.
 */
struct MultiRollResult {
    std::vector<int> rawRolls;  ///< Individual die results.
    int diceSum{0};             ///< Sum of all individual die results.
    int statModifier{0};        ///< Derived stat modifier.
    int proficiencyBonus{0};    ///< Level-based proficiency bonus.
    int expertiseBonus{0};      ///< Expertise bonus if applicable.
    int total{0};               ///< Grand total (diceSum + modifier + proficiency + expertise).
    std::string baseStat;       ///< Governing ability stat.
    std::string skillUsed;      ///< Skill or stat checked.
    std::string diceType;       ///< Dice type string (e.g. "d20").
    int diceCount{1};           ///< Number of dice thrown.
    bool isSkill{false};        ///< True if skill check, false if ability check.
    bool hasProficiency{false}; ///< True if proficient.
};

/**
 * @class DnD5eRules
 * @brief Stateless utility engine executing standard D&D 5e game mechanics calculations.
 *
 * Implements standard rules for ability score modifiers, level proficiency scaling,
 * skill-to-ability mappings, class normalization, and 4d6-drop-lowest stat generation.
 */
class DnD5eRules {
public:
    /** @brief The 6 core D&D 5e ability stats: STR, DEX, CON, INT, WIS, CHA. */
    static const std::vector<std::string> STATS;

    /** @brief List of recognized standard D&D 5e character classes. */
    static const std::vector<std::string> DND_CLASSES;

    /** @brief Map connecting each ability stat to its associated skill proficiencies. */
    static const std::map<std::string, std::vector<std::string>> SKILLS;

    /** @brief Complete flattened vector of all 18 D&D 5e skill names. */
    static const std::vector<std::string> ALL_SKILLS;

    static inline constexpr int MIN_STAT = 1;   ///< Minimum valid score for a stat.
    static inline constexpr int MAX_STAT = 30;  ///< Maximum valid score for a stat (5e cap).

    /**
     * @brief Calculates the standard ability modifier for a given score.
     * @param statValue Score between 1 and 30.
     * @return Modifier integer = floor((statValue - 10) / 2).
     */
    static int getModifier(int statValue);

    /**
     * @brief Calculates proficiency bonus based on character level.
     * @param level Character level (1-30).
     * @return Bonus value (+2 for lvl 1-4, +3 for 5-8, +4 for 9-12, +5 for 13-16, +6 for 17+).
     */
    static int getProficiencyBonus(int level);

    /**
     * @brief Determines the governing ability stat for a given skill.
     * @param skill Name of skill (e.g. "Athletics" -> "STR").
     * @return Ability stat string ("STR", "DEX", "INT", "WIS", or "CHA").
     * @throws std::invalid_argument If skill name is not recognized.
     */
    static std::string getSkillStat(std::string_view skill);

    /** @brief Checks if a string matches a recognized skill name. */
    static bool isSkill(std::string_view name);

    /** @brief Checks if a string matches one of the 6 ability stats. */
    static bool isStat(std::string_view name);

    /**
     * @brief Normalizes a class name string (e.g. "fighter" -> "Fighter").
     * @param className Raw class input string.
     * @return Properly capitalized class name.
     * @throws std::invalid_argument If class is invalid.
     */
    static std::string normalizeClass(std::string_view className);

    /**
     * @brief Performs full d20 check roll total calculation.
     * @param statValue Score of governing ability stat.
     * @param diceResult Result rolled on d20.
     * @param skillOrStat Target skill or stat name.
     * @param hasProficiency True if proficient.
     * @param level Character level.
     * @param characterClass Character class.
     * @param useExpertise True to apply double proficiency for Rogue/Bard.
     * @return Detailed RollResult struct.
     */
    static RollResult calculateRollTotal(
        int statValue,
        int diceResult,
        std::string_view skillOrStat,
        bool hasProficiency,
        int level,
        std::string_view characterClass,
        bool useExpertise
    );

    /**
     * @brief Returns the number of sides for a named dice type.
     * @param diceType String like "d4", "d6", "d8", "d10", "d20", "d100".
     * @return Number of sides (d100 returns 10, results are multiplied by 10 at roll time).
     * @throws std::invalid_argument If diceType is not recognized.
     */
    static int getDieSides(std::string_view diceType);

    /**
     * @brief Executes a full multi-dice roll with random generation and modifier calculation.
     * @param statValue Score of governing ability stat.
     * @param skillOrStat Target skill or stat name.
     * @param diceType Dice type string ("d4", "d6", "d8", "d10", "d20", "d100").
     * @param diceCount Number of dice to roll (1-10).
     * @param hasProficiency True if proficient.
     * @param level Character level.
     * @param characterClass Character class.
     * @param useExpertise True to apply double proficiency for Rogue/Bard.
     * @return Detailed MultiRollResult struct with individual die values.
     */
    static MultiRollResult executeRoll(
        int statValue,
        std::string_view skillOrStat,
        std::string_view diceType,
        int diceCount,
        bool hasProficiency,
        int level,
        std::string_view characterClass,
        bool useExpertise
    );

    /**
     * @brief Generates a random ability score using standard 4d6 drop lowest rules.
     * @return Integer between 3 and 18.
     */
    static int generate4d6DropLowest();
};

#endif // DND5ERULES_HPP
