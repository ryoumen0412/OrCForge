#include "CharacterFormViewModel.hpp"
#include "../domain/DnD5eRules.hpp"
#include <QStringList>

CharacterFormViewModel::CharacterFormViewModel(QObject* parent)
    : QObject(parent)
{}

QStringList CharacterFormViewModel::dndClasses() const {
    QStringList list;
    for (const auto& c : DnD5eRules::DND_CLASSES) {
        list.append(QString::fromStdString(c));
    }
    return list;
}

QStringList CharacterFormViewModel::stats() const {
    QStringList list;
    for (const auto& s : DnD5eRules::STATS) {
        list.append(QString::fromStdString(s));
    }
    return list;
}

QVariantMap CharacterFormViewModel::skillMap() const {
    QVariantMap map;
    for (const auto& [stat, skillList] : DnD5eRules::SKILLS) {
        QStringList skills;
        for (const auto& s : skillList) {
            skills.append(QString::fromStdString(s));
        }
        map[QString::fromStdString(stat)] = skills;
    }
    return map;
}

int CharacterFormViewModel::getModifier(int statValue) const {
    return DnD5eRules::getModifier(statValue);
}
