#include "DnD5eRules.hpp"
#include <cmath>
#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>

const std::vector<std::string> DnD5eRules::STATS = {
    "STR", "DEX", "CON", "INT", "WIS", "CHA"
};

const std::vector<std::string> DnD5eRules::DND_CLASSES = {
    "Barbarian", "Bard", "Cleric", "Druid", "Fighter", "Monk",
    "Paladin", "Ranger", "Rogue", "Sorcerer", "Warlock", "Wizard"
};

const std::map<std::string, std::vector<std::string>> DnD5eRules::SKILLS = {
    {"STR", {"Athletics"}},
    {"DEX", {"Acrobatics", "Sleight of Hand", "Stealth"}},
    {"CON", {}},
    {"INT", {"Arcana", "History", "Investigation", "Nature", "Religion"}},
    {"WIS", {"Animal Handling", "Insight", "Medicine", "Perception", "Survival"}},
    {"CHA", {"Deception", "Intimidation", "Performance", "Persuasion"}}
};

static std::vector<std::string> buildAllSkills() {
    std::vector<std::string> result;
    for (const auto& [stat, skillList] : DnD5eRules::SKILLS) {
        for (const auto& s : skillList) {
            result.push_back(s);
        }
    }
    return result;
}

const std::vector<std::string> DnD5eRules::ALL_SKILLS = buildAllSkills();

// Standard D&D 5e modifier formula: floor((stat - 10) / 2)
int DnD5eRules::getModifier(int statValue) {
    return static_cast<int>(std::floor((statValue - 10) / 2.0));
}

// Standard D&D 5e proficiency bonus formula scaling: 1 + ceil(level / 4)
// Level 1-4: +2, Level 5-8: +3, Level 9-12: +4, Level 13-16: +5, Level 17-20: +6
int DnD5eRules::getProficiencyBonus(int level) {
    int lvl = std::max(1, level);
    return 1 + static_cast<int>(std::ceil(lvl / 4.0));
}

std::string DnD5eRules::getSkillStat(std::string_view skill) {
    for (const auto& [stat, skillList] : SKILLS) {
        for (const auto& s : skillList) {
            if (s == skill) return stat;
        }
    }
    throw std::invalid_argument("Skill inválida: " + std::string(skill));
}

bool DnD5eRules::isSkill(std::string_view name) {
    return std::find(ALL_SKILLS.begin(), ALL_SKILLS.end(), name) != ALL_SKILLS.end();
}

bool DnD5eRules::isStat(std::string_view name) {
    return std::find(STATS.begin(), STATS.end(), name) != STATS.end();
}

std::string DnD5eRules::normalizeClass(std::string_view className) {
    std::string str(className);
    if (str.empty()) return "Fighter";

    std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) {
        return std::tolower(c);
    });
    str[0] = std::toupper(str[0]);

    for (const auto& dndClass : DND_CLASSES) {
        if (dndClass == str) return dndClass;
    }
    throw std::invalid_argument("Clase inválida: " + std::string(className));
}

RollResult DnD5eRules::calculateRollTotal(
    int statValue,
    int diceResult,
    std::string_view skillOrStat,
    bool hasProficiency,
    int level,
    std::string_view characterClass,
    bool useExpertise
) {
    RollResult result;
    result.diceResult = diceResult;

    if (isSkill(skillOrStat)) {
        result.baseStat = getSkillStat(skillOrStat);
        result.isSkill = true;
    } else if (isStat(skillOrStat)) {
        result.baseStat = std::string(skillOrStat);
        result.isSkill = false;
    } else {
        throw std::invalid_argument("Skill/Stat inválido: " + std::string(skillOrStat));
    }

    result.statModifier = getModifier(statValue);
    result.hasProficiency = result.isSkill && hasProficiency;

    if (result.hasProficiency) {
        result.proficiencyBonus = getProficiencyBonus(level);
    } else {
        result.proficiencyBonus = 0;
    }

    result.expertiseBonus = 0;
    bool isExpertiseClass = (characterClass == "Rogue" || characterClass == "Bard");
    if (useExpertise && isExpertiseClass && result.hasProficiency) {
        result.expertiseBonus = result.proficiencyBonus;
    }

    result.total = diceResult + result.statModifier + result.proficiencyBonus + result.expertiseBonus;
    return result;
}

int DnD5eRules::getDieSides(std::string_view diceType) {
    if (diceType == "d4")   return 4;
    if (diceType == "d6")   return 6;
    if (diceType == "d8")   return 8;
    if (diceType == "d10")  return 10;
    if (diceType == "d20")  return 20;
    if (diceType == "d100") return 10;  // d100 = d10 * 10
    throw std::invalid_argument("Tipo de dado no reconocido: " + std::string(diceType));
}

MultiRollResult DnD5eRules::executeRoll(
    int statValue,
    std::string_view skillOrStat,
    std::string_view diceType,
    int diceCount,
    bool hasProficiency,
    int level,
    std::string_view characterClass,
    bool useExpertise
) {
    MultiRollResult result;
    result.diceType = std::string(diceType);
    result.diceCount = std::max(1, std::min(diceCount, 10));
    result.skillUsed = std::string(skillOrStat);

    // Determine base stat
    if (isSkill(skillOrStat)) {
        result.baseStat = getSkillStat(skillOrStat);
        result.isSkill = true;
    } else if (isStat(skillOrStat)) {
        result.baseStat = std::string(skillOrStat);
        result.isSkill = false;
    } else {
        throw std::invalid_argument("Skill/Stat no reconocido: " + std::string(skillOrStat));
    }

    // Roll the dice
    int sides = getDieSides(diceType);
    bool isD100 = (diceType == "d100");

    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(1, sides);

    result.rawRolls.reserve(result.diceCount);
    result.diceSum = 0;
    for (int i = 0; i < result.diceCount; ++i) {
        int roll = dis(gen);
        if (isD100) roll *= 10;
        result.rawRolls.push_back(roll);
        result.diceSum += roll;
    }

    // Calculate modifiers
    result.statModifier = getModifier(statValue);
    result.hasProficiency = result.isSkill && hasProficiency;

    if (result.hasProficiency) {
        result.proficiencyBonus = getProficiencyBonus(level);
    } else {
        result.proficiencyBonus = 0;
    }

    result.expertiseBonus = 0;
    bool isExpertiseClass = (characterClass == "Rogue" || characterClass == "Bard");
    if (useExpertise && isExpertiseClass && result.hasProficiency) {
        result.expertiseBonus = result.proficiencyBonus;
    }

    result.total = result.diceSum + result.statModifier + result.proficiencyBonus + result.expertiseBonus;
    return result;
}

int DnD5eRules::generate4d6DropLowest() {
    thread_local std::mt19937 gen(std::random_device{}());
    thread_local std::uniform_int_distribution<> dis(1, 6);

    std::vector<int> rolls = {dis(gen), dis(gen), dis(gen), dis(gen)};
    std::sort(rolls.begin(), rolls.end());
    return rolls[1] + rolls[2] + rolls[3];
}
