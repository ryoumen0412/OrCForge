#include <gtest/gtest.h>
#include "persistence/SQLiteRepository.hpp"
#include "persistence/Base64JsonExporter.hpp"
#include <QTemporaryDir>
#include <QFile>
#include <QCoreApplication>

// Qt 6 requires a QCoreApplication instance for QSqlDatabase.
// Provide one via a GoogleTest Environment so it lives for all tests.
static int s_argc = 1;
static char s_arg0[] = "OrCForgeTests";
static char* s_argv[] = {s_arg0, nullptr};

class QtEnvironment : public ::testing::Environment {
public:
    void SetUp() override {
        m_app = std::make_unique<QCoreApplication>(s_argc, s_argv);
    }
    void TearDown() override {
        m_app.reset();
    }
private:
    std::unique_ptr<QCoreApplication> m_app;
};

static auto* const qtEnvRegistration =
    ::testing::AddGlobalTestEnvironment(new QtEnvironment);

TEST(PersistenceTest, SQLiteCRUDOperations) {
    QTemporaryDir tempDir;
    ASSERT_TRUE(tempDir.isValid());
    std::string dbPath = tempDir.path().toStdString() + "/test_orcforge.db";

    SQLiteRepository repo(dbPath);

    std::map<std::string, int> stats = {
        {"STR", 16}, {"DEX", 14}, {"CON", 12},
        {"INT", 10}, {"WIS", 8}, {"CHA", 15}
    };
    Character c("Gimli", stats, "Barbarian", {"Athletics"}, std::nullopt, std::nullopt, 3);
    std::string id = c.getId();

    EXPECT_TRUE(repo.saveCharacter(c));
    EXPECT_EQ(repo.count(), 1);

    auto loaded = repo.loadCharacter(id);
    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(loaded->getName(), "Gimli");
    EXPECT_EQ(loaded->getCharacterClass(), "Barbarian");
    EXPECT_EQ(loaded->getStat("STR"), 16);
    EXPECT_TRUE(loaded->hasProficiency("Athletics"));

    EXPECT_TRUE(repo.deleteCharacter(id));
    EXPECT_EQ(repo.count(), 0);
}

TEST(PersistenceTest, Base64JsonExportImport) {
    QTemporaryDir tempDir;
    ASSERT_TRUE(tempDir.isValid());

    std::string dbPath = tempDir.path().toStdString() + "/test_json.db";
    std::string jsonPath = tempDir.path().toStdString() + "/export_test.json";

    SQLiteRepository repo(dbPath);

    std::map<std::string, int> stats = {
        {"STR", 10}, {"DEX", 18}, {"CON", 14},
        {"INT", 12}, {"WIS", 14}, {"CHA", 8}
    };
    Character c("Legolas", stats, "Ranger", {"Perception", "Stealth"}, std::nullopt, std::nullopt, 7);
    repo.saveCharacter(c);

    auto chars = repo.loadAllCharacters();
    EXPECT_TRUE(Base64JsonExporter::exportToFile(chars, jsonPath));
    EXPECT_TRUE(QFile::exists(QString::fromStdString(jsonPath)));

    repo.clearAll();
    EXPECT_EQ(repo.count(), 0);

    EXPECT_TRUE(Base64JsonExporter::importFromFile(jsonPath, repo));
    EXPECT_EQ(repo.count(), 1);

    auto reloaded = repo.loadCharacter(c.getId());
    ASSERT_TRUE(reloaded.has_value());
    EXPECT_EQ(reloaded->getName(), "Legolas");
    EXPECT_EQ(reloaded->getCharacterClass(), "Ranger");
    EXPECT_TRUE(reloaded->hasProficiency("Perception"));
}
