#include "CharacterRosterViewModel.hpp"
#include "../persistence/Base64JsonExporter.hpp"
#include "../utils/ImageUtils.hpp"
#include <QUrl>
#include <QFileInfo>
#include <algorithm>
#include <iostream>

CharacterRosterViewModel::CharacterRosterViewModel(QObject* parent)
    : QAbstractListModel(parent)
{
    loadCharacters();
}

int CharacterRosterViewModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) return 0;
    return static_cast<int>(m_characters.size());
}

QVariant CharacterRosterViewModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= static_cast<int>(m_characters.size())) {
        return QVariant();
    }

    const auto& c = m_characters[index.row()];

    switch (role) {
    case IdRole:
        return QString::fromStdString(c.getId());
    case NameRole:
        return QString::fromStdString(c.getName());
    case LevelRole:
        return c.getLevel();
    case ClassRole:
        return QString::fromStdString(c.getCharacterClass());
    case ImagePathRole: {
        if (c.getImagePath().has_value()) {
            return QUrl::fromLocalFile(QString::fromStdString(*c.getImagePath())).toString();
        }
        return QString();
    }
    case StatsRole: {
        QVariantMap statsMap;
        for (const auto& [s, v] : c.getAllStats()) {
            statsMap[QString::fromStdString(s)] = v;
        }
        return statsMap;
    }
    case ModifiersRole: {
        QVariantMap modsMap;
        for (const auto& [s, m] : c.getAllModifiers()) {
            modsMap[QString::fromStdString(s)] = m;
        }
        return modsMap;
    }
    case ProficienciesRole: {
        QStringList profsList;
        for (const auto& p : c.getProficiencies()) {
            profsList.append(QString::fromStdString(p));
        }
        return profsList;
    }
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> CharacterRosterViewModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[NameRole] = "name";
    roles[LevelRole] = "level";
    roles[ClassRole] = "characterClass";
    roles[ImagePathRole] = "imagePath";
    roles[StatsRole] = "stats";
    roles[ModifiersRole] = "modifiers";
    roles[ProficienciesRole] = "proficiencies";
    return roles;
}

void CharacterRosterViewModel::loadCharacters() {
    beginResetModel();
    m_characters = m_repository.loadAllCharacters();
    endResetModel();
    emit countChanged();
    emit statusMessage(QString("Cargados %1 personajes correctamente").arg(m_characters.size()));
}

bool CharacterRosterViewModel::addOrUpdateCharacter(const QVariantMap& charData) {
    std::string id = charData.contains("id") ? charData["id"].toString().toStdString() : "";
    std::string name = charData["name"].toString().toStdString();
    std::string charClass = charData["characterClass"].toString().toStdString();
    int level = charData["level"].toInt();

    std::map<std::string, int> stats;
    QVariantMap statsMap = charData["stats"].toMap();
    for (const auto& s : DnD5eRules::STATS) {
        stats[s] = statsMap[QString::fromStdString(s)].toInt();
    }

    std::vector<std::string> profs;
    QVariantList profsList = charData["proficiencies"].toList();
    for (const auto& p : profsList) {
        profs.push_back(p.toString().toStdString());
    }

    std::optional<std::string> imagePath;
    if (charData.contains("imagePath") && !charData["imagePath"].toString().isEmpty()) {
        QString pathStr = charData["imagePath"].toString();
        if (pathStr.startsWith("file://")) {
            pathStr = QUrl(pathStr).toLocalFile();
        }
        std::string rawPath = pathStr.toStdString();

        // Copy image to app data if not already there
        auto savedPath = ImageUtils::saveCharacterImage(rawPath, id.empty() ? "temp" : id);
        if (savedPath.has_value()) {
            imagePath = *savedPath;
        } else {
            imagePath = rawPath;
        }
    }

    Character character(name, stats, charClass, profs, imagePath, id.empty() ? std::nullopt : std::make_optional(id), level);
    if (!m_repository.saveCharacter(character)) {
        emit statusMessage("Error guardando personaje en la base de datos");
        return false;
    }

    loadCharacters();
    emit statusMessage(QString("Personaje '%1' guardado correctamente").arg(QString::fromStdString(name)));
    return true;
}

bool CharacterRosterViewModel::deleteCharacter(const QString& id) {
    if (m_repository.deleteCharacter(id.toStdString())) {
        loadCharacters();
        emit statusMessage("Personaje eliminado correctamente");
        return true;
    }
    emit statusMessage("Error eliminando personaje");
    return false;
}

bool CharacterRosterViewModel::clearAll() {
    if (m_repository.clearAll()) {
        loadCharacters();
        emit statusMessage("Todos los personajes han sido eliminados");
        return true;
    }
    emit statusMessage("Error limpiando la base de datos");
    return false;
}

bool CharacterRosterViewModel::exportCharacters(const QString& filePath) {
    QString cleanPath = filePath;
    if (cleanPath.startsWith("file://")) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }

    if (Base64JsonExporter::exportToFile(m_characters, cleanPath.toStdString())) {
        emit statusMessage(QString("Personajes exportados correctamente a %1").arg(QFileInfo(cleanPath).fileName()));
        return true;
    }
    emit statusMessage("Error exportando personajes");
    return false;
}

bool CharacterRosterViewModel::importCharacters(const QString& filePath) {
    QString cleanPath = filePath;
    if (cleanPath.startsWith("file://")) {
        cleanPath = QUrl(cleanPath).toLocalFile();
    }

    if (Base64JsonExporter::importFromFile(cleanPath.toStdString(), m_repository)) {
        loadCharacters();
        emit statusMessage(QString("Personajes importados correctamente desde %1").arg(QFileInfo(cleanPath).fileName()));
        return true;
    }
    emit statusMessage("Error importando personajes");
    return false;
}

QVariantMap CharacterRosterViewModel::calculateRoll(const QString& id, int diceResult, const QString& skillOrStat, bool useExpertise) {
    QVariantMap res;
    auto optChar = m_repository.loadCharacter(id.toStdString());
    if (!optChar.has_value()) {
        res["error"] = "Personaje no encontrado";
        return res;
    }

    RollResult roll = optChar->calculateRollTotal(diceResult, skillOrStat.toStdString(), useExpertise);

    res["diceResult"] = roll.diceResult;
    res["statModifier"] = roll.statModifier;
    res["proficiencyBonus"] = roll.proficiencyBonus;
    res["expertiseBonus"] = roll.expertiseBonus;
    res["total"] = roll.total;
    res["baseStat"] = QString::fromStdString(roll.baseStat);
    res["isSkill"] = roll.isSkill;
    res["hasProficiency"] = roll.hasProficiency;
    res["characterName"] = QString::fromStdString(roll.characterName);
    res["skillUsed"] = QString::fromStdString(roll.skillUsed);

    return res;
}

QVariantMap CharacterRosterViewModel::executeMultiRoll(const QString& id, const QString& skillOrStat, const QString& diceType, int diceCount, bool useExpertise) {
    QVariantMap res;
    auto optChar = m_repository.loadCharacter(id.toStdString());
    if (!optChar.has_value()) {
        res["error"] = "Personaje no encontrado";
        return res;
    }

    const auto& c = *optChar;
    std::string skillStr = skillOrStat.toStdString();

    // Determine governing stat value
    int statValue = 10;
    if (DnD5eRules::isSkill(skillStr)) {
        std::string baseStat = DnD5eRules::getSkillStat(skillStr);
        statValue = c.getStat(baseStat);
    } else if (DnD5eRules::isStat(skillStr)) {
        statValue = c.getStat(skillStr);
    }

    // Check if character has proficiency in the skill
    bool hasProficiency = false;
    const auto& profs = c.getProficiencies();
    hasProficiency = std::find(profs.begin(), profs.end(), skillStr) != profs.end();

    try {
        MultiRollResult roll = DnD5eRules::executeRoll(
            statValue, skillStr, diceType.toStdString(), diceCount,
            hasProficiency, c.getLevel(), c.getCharacterClass(), useExpertise
        );

        // Convert raw rolls to QVariantList
        QVariantList rawRollsList;
        for (int r : roll.rawRolls) {
            rawRollsList.append(r);
        }

        res["rawRolls"] = rawRollsList;
        res["diceSum"] = roll.diceSum;
        res["statModifier"] = roll.statModifier;
        res["proficiencyBonus"] = roll.proficiencyBonus;
        res["expertiseBonus"] = roll.expertiseBonus;
        res["total"] = roll.total;
        res["baseStat"] = QString::fromStdString(roll.baseStat);
        res["isSkill"] = roll.isSkill;
        res["hasProficiency"] = roll.hasProficiency;
        res["skillUsed"] = QString::fromStdString(roll.skillUsed);
        res["diceType"] = QString::fromStdString(roll.diceType);
        res["diceCount"] = roll.diceCount;
    } catch (const std::exception& e) {
        res["error"] = QString::fromStdString(e.what());
    }

    return res;
}

QVariantMap CharacterRosterViewModel::getCharacterData(const QString& id) {
    QVariantMap map;
    auto optChar = m_repository.loadCharacter(id.toStdString());
    if (!optChar.has_value()) return map;

    const auto& c = *optChar;
    map["id"] = QString::fromStdString(c.getId());
    map["name"] = QString::fromStdString(c.getName());
    map["level"] = c.getLevel();
    map["characterClass"] = QString::fromStdString(c.getCharacterClass());
    if (c.getImagePath().has_value()) {
        map["imagePath"] = QUrl::fromLocalFile(QString::fromStdString(*c.getImagePath())).toString();
    } else {
        map["imagePath"] = "";
    }

    QVariantMap statsMap;
    for (const auto& [s, v] : c.getAllStats()) {
        statsMap[QString::fromStdString(s)] = v;
    }
    map["stats"] = statsMap;

    QStringList profsList;
    for (const auto& p : c.getProficiencies()) {
        profsList.append(QString::fromStdString(p));
    }
    map["proficiencies"] = profsList;

    return map;
}

QVariantList CharacterRosterViewModel::generate4d6Stats() {
    QVariantList list;
    for (int i = 0; i < 6; ++i) {
        list.append(DnD5eRules::generate4d6DropLowest());
    }
    return list;
}

QVariantMap CharacterRosterViewModel::validateFormData(
    const QString& name, int level, const QString& charClass, const QVariantList& profs, const QVariantMap& stats
) {
    std::map<std::string, int> statsMap;
    for (const auto& s : DnD5eRules::STATS) {
        statsMap[s] = stats[QString::fromStdString(s)].toInt();
    }

    std::vector<std::string> profsVec;
    for (const auto& p : profs) {
        profsVec.push_back(p.toString().toStdString());
    }

    auto val = Character::validate(name.toStdString(), statsMap, charClass.toStdString(), profsVec, level);

    QVariantMap res;
    res["isValid"] = val.isValid;
    res["errorMessage"] = QString::fromStdString(val.errorMessage);
    return res;
}
