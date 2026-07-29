#ifndef CHARACTERFORMVIEWMODEL_HPP
#define CHARACTERFORMVIEWMODEL_HPP

/**
 * @file CharacterFormViewModel.hpp
 * @brief ViewModel providing static reference data (classes, stats, skill maps) to QML character forms.
 */

#include <QObject>
#include <QStringList>
#include <QVariantMap>

/**
 * @class CharacterFormViewModel
 * @brief Helper ViewModel exposing constant D&D 5e rule lookup lists and calculation helpers to QML forms.
 */
class CharacterFormViewModel : public QObject {
    Q_OBJECT
    /** @property dndClasses Constant QStringList of all 12 standard D&D 5e classes. */
    Q_PROPERTY(QStringList dndClasses READ dndClasses CONSTANT)

    /** @property stats Constant QStringList of the 6 ability stats ("STR", "DEX", etc.). */
    Q_PROPERTY(QStringList stats READ stats CONSTANT)

    /** @property skillMap Constant QVariantMap mapping ability stat names to their associated skills. */
    Q_PROPERTY(QVariantMap skillMap READ skillMap CONSTANT)

public:
    /**
     * @brief Constructs the CharacterFormViewModel.
     * @param parent Optional parent QObject.
     */
    explicit CharacterFormViewModel(QObject* parent = nullptr);

    /** @brief Default destructor. */
    ~CharacterFormViewModel() override = default;

    /** @brief Returns list of available D&D 5e classes. */
    QStringList dndClasses() const;

    /** @brief Returns list of 6 ability stat keys. */
    QStringList stats() const;

    /** @brief Returns mapping of stats to list of skill names. */
    QVariantMap skillMap() const;

    /**
     * @brief Utility method for calculating ability modifiers directly in QML forms.
     * @param statValue Score (1-30).
     * @return Modifier integer value.
     */
    Q_INVOKABLE int getModifier(int statValue) const;
};

#endif // CHARACTERFORMVIEWMODEL_HPP
