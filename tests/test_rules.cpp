#include <gtest/gtest.h>
#include "domain/DnD5eRules.hpp"

TEST(DnD5eRulesTest, ModifierCalculation) {
    EXPECT_EQ(DnD5eRules::getModifier(1), -5);
    EXPECT_EQ(DnD5eRules::getModifier(8), -1);
    EXPECT_EQ(DnD5eRules::getModifier(10), 0);
    EXPECT_EQ(DnD5eRules::getModifier(11), 0);
    EXPECT_EQ(DnD5eRules::getModifier(12), 1);
    EXPECT_EQ(DnD5eRules::getModifier(16), 3);
    EXPECT_EQ(DnD5eRules::getModifier(20), 5);
}

TEST(DnD5eRulesTest, ProficiencyBonusScaling) {
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(1), 2);
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(4), 2);
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(5), 3);
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(8), 3);
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(9), 4);
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(13), 5);
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(17), 6);
    EXPECT_EQ(DnD5eRules::getProficiencyBonus(20), 6);
}

TEST(DnD5eRulesTest, RollCalculationAndExpertise) {
    // Stat 16 (+3), d20 roll 10, Skill Athletics (STR), Level 5 (+3 Prof), Rogue + Expertise
    auto res = DnD5eRules::calculateRollTotal(16, 10, "Athletics", true, 5, "Rogue", true);

    EXPECT_EQ(res.diceResult, 10);
    EXPECT_EQ(res.statModifier, 3);
    EXPECT_EQ(res.proficiencyBonus, 3);
    EXPECT_EQ(res.expertiseBonus, 3); // Doubles proficiency for Rogue
    EXPECT_EQ(res.total, 19);

    // Non-expertise class (Fighter) should ignore expertise bonus
    res = DnD5eRules::calculateRollTotal(16, 10, "Athletics", true, 5, "Fighter", true);
    EXPECT_EQ(res.expertiseBonus, 0);
    EXPECT_EQ(res.total, 16);
}

TEST(DnD5eRulesTest, Random4d6Bounds) {
    for (int i = 0; i < 100; ++i) {
        int stat = DnD5eRules::generate4d6DropLowest();
        EXPECT_GE(stat, 3);
        EXPECT_LE(stat, 18);
    }
}
