#include "Character.hpp"
#include <random>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

std::string Character::generateUUID() {
    // thread_local ensures thread-safety without lock overhead during multi-threaded character creation
    thread_local std::mt19937 gen(std::random_device{}());
    thread_local std::uniform_int_distribution<> dis(0, 15);
    static const char* v = "0123456789abcdef";

    std::stringstream ss;
    for (int i = 0; i < 36; ++i) {
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            ss << "-";
        } else if (i == 14) {
            ss << "4"; // RFC 4122 UUID Version 4
        } else if (i == 19) {
            ss << v[(dis(gen) & 0x3) | 0x8]; // RFC 4122 Variant (bits 10xx)
        } else {
            ss << v[dis(gen)];
        }
    }
    return ss.str();
}

Character::Character()
    : m_id(generateUUID()), m_name("Nuevo Personaje") {
    for (const auto& stat : DnD5eRules::STATS) {
        m_stats[stat] = 10;
    }
}

Character::Character(
    std::string name,
    std::map<std::string, int> stats,
    std::string characterClass,
    std::vector<std::string> proficiencies,
    std::optional<std::string> imagePath,
    std::optional<std::string> id,
    int level
) : m_id(id.has_value() ? *id : generateUUID()),
    m_name(std::move(name)),
    m_imagePath(std::move(imagePath)),
    m_proficiencies(std::move(proficiencies))
{
    setLevel(level);
    setCharacterClass(characterClass);

    for (const auto& stat : DnD5eRules::STATS) {
        auto it = stats.find(stat);
        if (it == stats.end()) {
            throw std::invalid_argument("Falta el stat requerido: " + stat);
        }
        setStat(stat, it->second);
    }
}

void Character::setLevel(int level) {
    if (level < 1 || level > 30) {
        throw std::invalid_argument("El nivel debe estar entre 1 y 30");
    }
    m_level = level;
}

void Character::setCharacterClass(const std::string& characterClass) {
    m_characterClass = DnD5eRules::normalizeClass(characterClass);
}

int Character::getStat(const std::string& stat) const {
    auto it = m_stats.find(stat);
    if (it == m_stats.end()) {
        throw std::invalid_argument("Stat inválido: " + stat);
    }
    return it->second;
}

void Character::setStat(const std::string& stat, int value) {
    if (!DnD5eRules::isStat(stat)) {
        throw std::invalid_argument("Stat inválido: " + stat);
    }
    if (value < DnD5eRules::MIN_STAT || value > DnD5eRules::MAX_STAT) {
        throw std::invalid_argument("Stat debe estar entre 1 y 30");
    }
    m_stats[stat] = value;
}

int Character::getModifier(const std::string& stat) const {
    return DnD5eRules::getModifier(getStat(stat));
}

std::map<std::string, int> Character::getAllModifiers() const {
    std::map<std::string, int> modifiers;
    for (const auto& stat : DnD5eRules::STATS) {
        modifiers[stat] = getModifier(stat);
    }
    return modifiers;
}

bool Character::hasProficiency(const std::string& skill) const {
    return std::find(m_proficiencies.begin(), m_proficiencies.end(), skill) != m_proficiencies.end();
}

RollResult Character::calculateRollTotal(int diceResult, const std::string& skillOrStat, bool useExpertise) const {
    int statValue = 10;
    if (DnD5eRules::isSkill(skillOrStat)) {
        std::string baseStat = DnD5eRules::getSkillStat(skillOrStat);
        statValue = getStat(baseStat);
    } else if (DnD5eRules::isStat(skillOrStat)) {
        statValue = getStat(skillOrStat);
    }

    auto res = DnD5eRules::calculateRollTotal(
        statValue,
        diceResult,
        skillOrStat,
        hasProficiency(skillOrStat),
        m_level,
        m_characterClass,
        useExpertise
    );

    res.characterName = m_name;
    res.skillUsed = skillOrStat;
    return res;
}

CharacterValidationResult Character::validate(
    const std::string& name,
    const std::map<std::string, int>& stats,
    const std::string& characterClass,
    const std::vector<std::string>& proficiencies,
    int level
) {
    CharacterValidationResult res;

    if (name.empty() || name.find_first_not_of(" \t\n\v\f\r") == std::string::npos) {
        res.errorMessage = "El nombre del personaje no puede estar vacío";
        return res;
    }
    if (name.length() > 50) {
        res.errorMessage = "El nombre del personaje no puede tener más de 50 caracteres";
        return res;
    }

    if (level < 1 || level > 30) {
        res.errorMessage = "El nivel del personaje debe estar entre 1 y 30";
        return res;
    }

    try {
        DnD5eRules::normalizeClass(characterClass);
    } catch (const std::exception& e) {
        res.errorMessage = e.what();
        return res;
    }

    for (const auto& skill : proficiencies) {
        if (!DnD5eRules::isSkill(skill)) {
            res.errorMessage = "Skill inválida: " + skill;
            return res;
        }
    }

    for (const auto& reqStat : DnD5eRules::STATS) {
        auto it = stats.find(reqStat);
        if (it == stats.end()) {
            res.errorMessage = "Falta el stat requerido: " + reqStat;
            return res;
        }
        if (it->second < DnD5eRules::MIN_STAT || it->second > DnD5eRules::MAX_STAT) {
            res.errorMessage = "El stat " + reqStat + " debe estar entre 1 y 30";
            return res;
        }
    }

    res.isValid = true;
    res.errorMessage = "Datos válidos";
    return res;
}
