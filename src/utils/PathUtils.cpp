#include "PathUtils.hpp"
#include <QStandardPaths>
#include <QDir>

std::string PathUtils::getDataDirectory() {
    QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(appData);
    if (!dir.exists("data")) {
        dir.mkpath("data");
    }
    return dir.filePath("data").toStdString();
}

std::string PathUtils::getImagesDirectory() {
    QString dataDir = QString::fromStdString(getDataDirectory());
    QDir dir(dataDir);
    if (!dir.exists("character_images")) {
        dir.mkpath("character_images");
    }
    return dir.filePath("character_images").toStdString();
}

std::string PathUtils::getDatabasePath() {
    QString dataDir = QString::fromStdString(getDataDirectory());
    QDir dir(dataDir);
    return dir.filePath("orcforge.db").toStdString();
}

void PathUtils::ensureDirectoriesExist() {
    getDataDirectory();
    getImagesDirectory();
}
