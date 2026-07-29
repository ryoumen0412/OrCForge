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

TEST(DnD5eRulesTest, GetDieSidesValid) {
    EXPECT_EQ(DnD5eRules::getDieSides("d4"), 4);
    EXPECT_EQ(DnD5eRules::getDieSides("d6"), 6);
    EXPECT_EQ(DnD5eRules::getDieSides("d8"), 8);
    EXPECT_EQ(DnD5eRules::getDieSides("d10"), 10);
    EXPECT_EQ(DnD5eRules::getDieSides("d20"), 20);
    EXPECT_EQ(DnD5eRules::getDieSides("d100"), 10);  // Internal sides; results scaled x10
}

TEST(DnD5eRulesTest, GetDieSidesInvalidThrows) {
    EXPECT_THROW(DnD5eRules::getDieSides("d3"), std::invalid_argument);
    EXPECT_THROW(DnD5eRules::getDieSides("d12"), std::invalid_argument);
    EXPECT_THROW(DnD5eRules::getDieSides(""), std::invalid_argument);
}

TEST(DnD5eRulesTest, ExecuteRollD20Bounds) {
    for (int i = 0; i < 50; ++i) {
        auto res = DnD5eRules::executeRoll(10, "STR", "d20", 1, false, 1, "Fighter", false);
        EXPECT_EQ(res.rawRolls.size(), 1u);
        EXPECT_GE(res.rawRolls[0], 1);
        EXPECT_LE(res.rawRolls[0], 20);
        EXPECT_EQ(res.diceSum, res.rawRolls[0]);
        EXPECT_EQ(res.diceType, "d20");
        EXPECT_EQ(res.diceCount, 1);
        EXPECT_EQ(res.baseStat, "STR");
        EXPECT_FALSE(res.isSkill);
    }
}

TEST(DnD5eRulesTest, ExecuteRollMultipleDice) {
    auto res = DnD5eRules::executeRoll(10, "DEX", "d6", 3, false, 1, "Fighter", false);
    EXPECT_EQ(res.rawRolls.size(), 3u);
    int sum = 0;
    for (int r : res.rawRolls) {
        EXPECT_GE(r, 1);
        EXPECT_LE(r, 6);
        sum += r;
    }
    EXPECT_EQ(res.diceSum, sum);
    EXPECT_EQ(res.diceType, "d6");
    EXPECT_EQ(res.diceCount, 3);
}

TEST(DnD5eRulesTest, ExecuteRollD100Scaling) {
    for (int i = 0; i < 50; ++i) {
        auto res = DnD5eRules::executeRoll(10, "WIS", "d100", 1, false, 1, "Fighter", false);
        EXPECT_EQ(res.rawRolls.size(), 1u);
        EXPECT_GE(res.rawRolls[0], 10);
        EXPECT_LE(res.rawRolls[0], 100);
        EXPECT_EQ(res.rawRolls[0] % 10, 0);  // Must be multiple of 10
    }
}

TEST(DnD5eRulesTest, ExecuteRollWithModifiers) {
    // STR 16 => +3 modifier, Athletics (STR skill), Level 5 => +3 Prof, Rogue + Expertise
    auto res = DnD5eRules::executeRoll(16, "Athletics", "d20", 1, true, 5, "Rogue", true);
    EXPECT_EQ(res.statModifier, 3);
    EXPECT_EQ(res.proficiencyBonus, 3);
    EXPECT_EQ(res.expertiseBonus, 3);  // Double proficiency for Rogue
    EXPECT_TRUE(res.isSkill);
    EXPECT_TRUE(res.hasProficiency);
    EXPECT_EQ(res.baseStat, "STR");
    EXPECT_EQ(res.total, res.diceSum + 3 + 3 + 3);
}

TEST(DnD5eRulesTest, ExecuteRollDiceCountClamped) {
    // Dice count should clamp to [1, 10]
    auto res = DnD5eRules::executeRoll(10, "STR", "d4", 15, false, 1, "Fighter", false);
    EXPECT_EQ(res.diceCount, 10);
    EXPECT_EQ(res.rawRolls.size(), 10u);

    res = DnD5eRules::executeRoll(10, "STR", "d4", 0, false, 1, "Fighter", false);
    EXPECT_EQ(res.diceCount, 1);
    EXPECT_EQ(res.rawRolls.size(), 1u);
}
