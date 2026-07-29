#include "SQLiteRepository.hpp"
#include "../utils/PathUtils.hpp"
#include "../utils/ImageUtils.hpp"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QUuid>
#include <QDebug>

SQLiteRepository::SQLiteRepository(const std::string& dbPath) {
    if (dbPath.empty()) {
        m_dbPath = PathUtils::getDatabasePath();
    } else {
        m_dbPath = dbPath;
    }
    m_connectionName = "OrCForgeDb_" + QUuid::createUuid().toString().toStdString();
    initDatabase();
}

SQLiteRepository::~SQLiteRepository() {
    std::lock_guard<std::mutex> lock(m_mutex);
    QString connName = QString::fromStdString(m_connectionName);
    {
        QSqlDatabase db = QSqlDatabase::database(connName);
        if (db.isOpen()) {
            db.close();
        }
    }
    QSqlDatabase::removeDatabase(connName);
}

bool SQLiteRepository::initDatabase() {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_initialized) return true;

    PathUtils::ensureDirectoriesExist();

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", QString::fromStdString(m_connectionName));
    db.setDatabaseName(QString::fromStdString(m_dbPath));

    if (!db.open()) {
        qWarning() << "Error abriendo SQLite:" << db.lastError().text();
        return false;
    }

    // Enable foreign key enforcement — required for ON DELETE CASCADE
    QSqlQuery pragmaQuery(db);
    pragmaQuery.exec("PRAGMA foreign_keys = ON;");

    setupSchema();
    m_initialized = true;
    return true;
}

void SQLiteRepository::setupSchema() {
    QSqlDatabase db = QSqlDatabase::database(QString::fromStdString(m_connectionName));
    QSqlQuery q(db);

    q.exec("CREATE TABLE IF NOT EXISTS characters ("
           "id TEXT PRIMARY KEY, "
           "name TEXT NOT NULL, "
           "character_class TEXT NOT NULL, "
           "level INTEGER NOT NULL, "
           "image_path TEXT, "
           "str_stat INTEGER NOT NULL, "
           "dex_stat INTEGER NOT NULL, "
           "con_stat INTEGER NOT NULL, "
           "int_stat INTEGER NOT NULL, "
           "wis_stat INTEGER NOT NULL, "
           "cha_stat INTEGER NOT NULL"
           ");");

    q.exec("CREATE TABLE IF NOT EXISTS character_proficiencies ("
           "character_id TEXT NOT NULL, "
           "skill_name TEXT NOT NULL, "
           "PRIMARY KEY (character_id, skill_name), "
           "FOREIGN KEY (character_id) REFERENCES characters(id) ON DELETE CASCADE"
           ");");
}

bool SQLiteRepository::saveCharacter(const Character& character) {
    std::lock_guard<std::mutex> lock(m_mutex);
    QSqlDatabase db = QSqlDatabase::database(QString::fromStdString(m_connectionName));

    db.transaction();

    QSqlQuery q(db);
    q.prepare("INSERT OR REPLACE INTO characters "
              "(id, name, character_class, level, image_path, str_stat, dex_stat, con_stat, int_stat, wis_stat, cha_stat) "
              "VALUES (:id, :name, :class, :level, :image, :str, :dex, :con, :int, :wis, :cha);");

    q.bindValue(":id", QString::fromStdString(character.getId()));
    q.bindValue(":name", QString::fromStdString(character.getName()));
    q.bindValue(":class", QString::fromStdString(character.getCharacterClass()));
    q.bindValue(":level", character.getLevel());

    if (character.getImagePath().has_value()) {
        q.bindValue(":image", QString::fromStdString(*character.getImagePath()));
    } else {
        q.bindValue(":image", QVariant(QMetaType(QMetaType::QString)));
    }

    q.bindValue(":str", character.getStat("STR"));
    q.bindValue(":dex", character.getStat("DEX"));
    q.bindValue(":con", character.getStat("CON"));
    q.bindValue(":int", character.getStat("INT"));
    q.bindValue(":wis", character.getStat("WIS"));
    q.bindValue(":cha", character.getStat("CHA"));

    if (!q.exec()) {
        db.rollback();
        qWarning() << "Error insertando personaje:" << q.lastError().text();
        return false;
    }

    // Actualizar proficiencies
    QSqlQuery delProf(db);
    delProf.prepare("DELETE FROM character_proficiencies WHERE character_id = :id;");
    delProf.bindValue(":id", QString::fromStdString(character.getId()));
    if (!delProf.exec()) {
        db.rollback();
        qWarning() << "Error eliminando proficiencies anteriores:" << delProf.lastError().text();
        return false;
    }

    for (const auto& skill : character.getProficiencies()) {
        QSqlQuery insProf(db);
        insProf.prepare("INSERT INTO character_proficiencies (character_id, skill_name) VALUES (:id, :skill);");
        insProf.bindValue(":id", QString::fromStdString(character.getId()));
        insProf.bindValue(":skill", QString::fromStdString(skill));
        if (!insProf.exec()) {
            db.rollback();
            qWarning() << "Error insertando proficiency:" << insProf.lastError().text();
            return false;
        }
    }

    return db.commit();
}

std::optional<Character> SQLiteRepository::loadCharacter(const std::string& id) {
    std::lock_guard<std::mutex> lock(m_mutex);
    QSqlDatabase db = QSqlDatabase::database(QString::fromStdString(m_connectionName));

    QSqlQuery q(db);
    q.prepare("SELECT name, character_class, level, image_path, str_stat, dex_stat, con_stat, int_stat, wis_stat, cha_stat "
              "FROM characters WHERE id = :id;");
    q.bindValue(":id", QString::fromStdString(id));

    if (!q.exec() || !q.next()) return std::nullopt;

    std::string name = q.value(0).toString().toStdString();
    std::string charClass = q.value(1).toString().toStdString();
    int level = q.value(2).toInt();

    std::optional<std::string> imagePath;
    if (!q.value(3).isNull()) {
        imagePath = q.value(3).toString().toStdString();
    }

    std::map<std::string, int> stats = {
        {"STR", q.value(4).toInt()},
        {"DEX", q.value(5).toInt()},
        {"CON", q.value(6).toInt()},
        {"INT", q.value(7).toInt()},
        {"WIS", q.value(8).toInt()},
        {"CHA", q.value(9).toInt()}
    };

    // Load proficiencies
    std::vector<std::string> proficiencies;
    QSqlQuery profQuery(db);
    profQuery.prepare("SELECT skill_name FROM character_proficiencies WHERE character_id = :id;");
    profQuery.bindValue(":id", QString::fromStdString(id));
    if (profQuery.exec()) {
        while (profQuery.next()) {
            proficiencies.push_back(profQuery.value(0).toString().toStdString());
        }
    }

    return Character(name, stats, charClass, proficiencies, imagePath, id, level);
}

std::vector<Character> SQLiteRepository::loadAllCharacters() {
    std::lock_guard<std::mutex> lock(m_mutex);
    QSqlDatabase db = QSqlDatabase::database(QString::fromStdString(m_connectionName));

    std::vector<Character> result;
    QSqlQuery q("SELECT id, name, character_class, level, image_path, str_stat, dex_stat, con_stat, int_stat, wis_stat, cha_stat FROM characters;", db);

    while (q.next()) {
        std::string id = q.value(0).toString().toStdString();
        std::string name = q.value(1).toString().toStdString();
        std::string charClass = q.value(2).toString().toStdString();
        int level = q.value(3).toInt();

        std::optional<std::string> imagePath;
        if (!q.value(4).isNull()) {
            imagePath = q.value(4).toString().toStdString();
        }

        std::map<std::string, int> stats = {
            {"STR", q.value(5).toInt()},
            {"DEX", q.value(6).toInt()},
            {"CON", q.value(7).toInt()},
            {"INT", q.value(8).toInt()},
            {"WIS", q.value(9).toInt()},
            {"CHA", q.value(10).toInt()}
        };

        std::vector<std::string> proficiencies;
        QSqlQuery profQuery(db);
        profQuery.prepare("SELECT skill_name FROM character_proficiencies WHERE character_id = :id;");
        profQuery.bindValue(":id", QString::fromStdString(id));
        if (profQuery.exec()) {
            while (profQuery.next()) {
                proficiencies.push_back(profQuery.value(0).toString().toStdString());
            }
        }

        result.emplace_back(name, stats, charClass, proficiencies, imagePath, id, level);
    }

    return result;
}

bool SQLiteRepository::deleteCharacter(const std::string& id) {
    std::lock_guard<std::mutex> lock(m_mutex);
    QSqlDatabase db = QSqlDatabase::database(QString::fromStdString(m_connectionName));

    // Get image path first to clean up local file
    QSqlQuery imgQuery(db);
    imgQuery.prepare("SELECT image_path FROM characters WHERE id = :id;");
    imgQuery.bindValue(":id", QString::fromStdString(id));
    if (imgQuery.exec() && imgQuery.next()) {
        if (!imgQuery.value(0).isNull()) {
            ImageUtils::deleteCharacterImage(imgQuery.value(0).toString().toStdString());
        }
    }

    QSqlQuery q(db);
    q.prepare("DELETE FROM characters WHERE id = :id;");
    q.bindValue(":id", QString::fromStdString(id));
    return q.exec();
}

bool SQLiteRepository::clearAll() {
    std::lock_guard<std::mutex> lock(m_mutex);
    QSqlDatabase db = QSqlDatabase::database(QString::fromStdString(m_connectionName));

    db.transaction();

    QSqlQuery q1(db);
    if (!q1.exec("DELETE FROM character_proficiencies;")) {
        db.rollback();
        qWarning() << "Error limpiando proficiencies:" << q1.lastError().text();
        return false;
    }

    QSqlQuery q2(db);
    if (!q2.exec("DELETE FROM characters;")) {
        db.rollback();
        qWarning() << "Error limpiando personajes:" << q2.lastError().text();
        return false;
    }

    return db.commit();
}

int SQLiteRepository::count() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    QSqlDatabase db = QSqlDatabase::database(QString::fromStdString(m_connectionName));
    QSqlQuery q("SELECT COUNT(*) FROM characters;", db);
    if (q.next()) {
        return q.value(0).toInt();
    }
    return 0;
}
