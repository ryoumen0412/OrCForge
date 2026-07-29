#include "Base64JsonExporter.hpp"
#include "../utils/ImageUtils.hpp"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QFileInfo>
#include <QDebug>

bool Base64JsonExporter::exportToFile(const std::vector<Character>& characters, const std::string& filePath) {
    QJsonObject rootObj;

    for (const auto& c : characters) {
        QJsonObject charObj;
        charObj["id"] = QString::fromStdString(c.getId());
        charObj["name"] = QString::fromStdString(c.getName());
        charObj["level"] = c.getLevel();
        charObj["character_class"] = QString::fromStdString(c.getCharacterClass());

        QJsonArray profsArray;
        for (const auto& p : c.getProficiencies()) {
            profsArray.append(QString::fromStdString(p));
        }
        charObj["proficiencies"] = profsArray;

        if (c.getImagePath().has_value()) {
            charObj["image_path"] = QString::fromStdString(*c.getImagePath());
            auto b64 = ImageUtils::imageToBase64(*c.getImagePath());
            if (b64.has_value()) {
                charObj["image_base64"] = QString::fromStdString(*b64);
            }
        } else {
            charObj["image_path"] = QJsonValue::Null;
        }

        QJsonObject statsObj;
        for (const auto& [stat, val] : c.getAllStats()) {
            statsObj[QString::fromStdString(stat)] = val;
        }
        charObj["stats"] = statsObj;

        QJsonObject modsObj;
        for (const auto& [stat, mod] : c.getAllModifiers()) {
            modsObj[QString::fromStdString(stat)] = mod;
        }
        charObj["modifiers"] = modsObj;

        rootObj[QString::fromStdString(c.getId())] = charObj;
    }

    QJsonDocument doc(rootObj);
    QFile file(QString::fromStdString(filePath));
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Error abriendo archivo para exportar:" << QString::fromStdString(filePath);
        return false;
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

bool Base64JsonExporter::importFromFile(const std::string& filePath, SQLiteRepository& repo) {
    QFile file(QString::fromStdString(filePath));
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Error abriendo archivo para importar:" << QString::fromStdString(filePath);
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseErr;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseErr);
    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "Error parseando JSON:" << parseErr.errorString();
        return false;
    }

    QJsonObject rootObj = doc.object();
    for (auto it = rootObj.begin(); it != rootObj.end(); ++it) {
        QString charId = it.key();
        QJsonObject charObj = it.value().toObject();

        std::string name = charObj["name"].toString().toStdString();
        std::string charClass = charObj.contains("character_class") ? charObj["character_class"].toString().toStdString() : "Fighter";
        int level = charObj.contains("level") ? charObj["level"].toInt() : 1;

        std::map<std::string, int> stats;
        QJsonObject statsObj = charObj["stats"].toObject();
        for (const auto& statName : DnD5eRules::STATS) {
            stats[statName] = statsObj.contains(QString::fromStdString(statName)) ? statsObj[QString::fromStdString(statName)].toInt() : 10;
        }

        std::vector<std::string> profs;
        QJsonArray profsArray = charObj["proficiencies"].toArray();
        for (const auto& p : profsArray) {
            profs.push_back(p.toString().toStdString());
        }

        std::optional<std::string> localImgPath;
        if (charObj.contains("image_base64") && !charObj["image_base64"].isNull()) {
            std::string b64Str = charObj["image_base64"].toString().toStdString();
            std::string ext = ".png";
            if (charObj.contains("image_path") && !charObj["image_path"].isNull()) {
                QFileInfo info(charObj["image_path"].toString());
                ext = info.suffix().toLower().prepend(".").toStdString();
            }
            localImgPath = ImageUtils::base64ToImage(b64Str, charId.toStdString(), ext);
        } else if (charObj.contains("image_path") && !charObj["image_path"].isNull()) {
            std::string origPath = charObj["image_path"].toString().toStdString();
            if (QFile::exists(QString::fromStdString(origPath))) {
                localImgPath = origPath;
            }
        }

        Character character(name, stats, charClass, profs, localImgPath, charId.toStdString(), level);
        repo.saveCharacter(character);
    }

    return true;
}
