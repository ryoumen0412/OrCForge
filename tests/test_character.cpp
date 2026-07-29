#include <gtest/gtest.h>
#include "domain/Character.hpp"

TEST(CharacterTest, CharacterCreationAndDefaults) {
    std::map<std::string, int> stats = {
        {"STR", 16}, {"DEX", 14}, {"CON", 12},
        {"INT", 10}, {"WIS", 8}, {"CHA", 15}
    };
    Character c("Thorin", stats, "Fighter", {"Athletics"}, std::nullopt, std::nullopt, 5);

    EXPECT_EQ(c.getName(), "Thorin");
    EXPECT_EQ(c.getCharacterClass(), "Fighter");
    EXPECT_EQ(c.getLevel(), 5);
    EXPECT_EQ(c.getStat("STR"), 16);
    EXPECT_EQ(c.getModifier("STR"), 3);
    EXPECT_TRUE(c.hasProficiency("Athletics"));
    EXPECT_FALSE(c.hasProficiency("Stealth"));
}

TEST(CharacterTest, InvalidLevelOrStatThrows) {
    std::map<std::string, int> stats = {
        {"STR", 16}, {"DEX", 14}, {"CON", 12},
        {"INT", 10}, {"WIS", 8}, {"CHA", 15}
    };

    EXPECT_THROW(Character("Thorin", stats, "Fighter", {}, std::nullopt, std::nullopt, 0), std::invalid_argument);
    EXPECT_THROW(Character("Thorin", stats, "Fighter", {}, std::nullopt, std::nullopt, 31), std::invalid_argument);

    stats["STR"] = 35;
    EXPECT_THROW(Character("Thorin", stats, "Fighter"), std::invalid_argument);
}

TEST(CharacterTest, ValidationHelper) {
    std::map<std::string, int> stats = {
        {"STR", 16}, {"DEX", 14}, {"CON", 12},
        {"INT", 10}, {"WIS", 8}, {"CHA", 15}
    };

    auto val = Character::validate("", stats, "Fighter");
    EXPECT_FALSE(val.isValid);

    val = Character::validate("Thorin", stats, "InvalidClass");
    EXPECT_FALSE(val.isValid);

    val = Character::validate("Thorin", stats, "Rogue", {"Athletics"}, 5);
    EXPECT_TRUE(val.isValid);
}
