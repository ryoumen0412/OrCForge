#include "ImageUtils.hpp"
#include "PathUtils.hpp"
#include <QImageReader>
#include <QFileInfo>
#include <QDir>
#include <QFile>
#include <QByteArray>
#include <set>

static const std::set<std::string> SUPPORTED_EXTENSIONS = {
    ".jpg", ".jpeg", ".png", ".gif", ".bmp"
};

bool ImageUtils::isValidImage(const std::string& filePath) {
    QFileInfo info(QString::fromStdString(filePath));
    if (!info.exists() || !info.isFile()) return false;

    std::string ext = info.suffix().toLower().prepend(".").toStdString();
    if (SUPPORTED_EXTENSIONS.find(ext) == SUPPORTED_EXTENSIONS.end()) {
        return false;
    }

    QImageReader reader(info.absoluteFilePath());
    return reader.canRead();
}

std::optional<std::string> ImageUtils::saveCharacterImage(const std::string& sourcePath, const std::string& characterId) {
    if (!isValidImage(sourcePath)) return std::nullopt;

    QFileInfo info(QString::fromStdString(sourcePath));
    QString ext = info.suffix().toLower().prepend(".");
    QString targetFilename = QString::fromStdString(characterId) + ext;

    QString imagesDir = QString::fromStdString(PathUtils::getImagesDirectory());
    QString targetPath = QDir(imagesDir).filePath(targetFilename);

    // Overwrite existing if present
    if (QFile::exists(targetPath)) {
        QFile::remove(targetPath);
    }

    if (QFile::copy(info.absoluteFilePath(), targetPath)) {
        return targetPath.toStdString();
    }
    return std::nullopt;
}

std::optional<std::string> ImageUtils::imageToBase64(const std::string& imagePath) {
    QFile file(QString::fromStdString(imagePath));
    if (!file.open(QIODevice::ReadOnly)) return std::nullopt;

    QByteArray data = file.readAll();
    file.close();
    return data.toBase64().toStdString();
}

std::optional<std::string> ImageUtils::base64ToImage(
    const std::string& base64Data,
    const std::string& characterId,
    const std::string& extension
) {
    QByteArray bytes = QByteArray::fromBase64(QByteArray::fromStdString(base64Data));
    if (bytes.isEmpty()) return std::nullopt;

    QString imagesDir = QString::fromStdString(PathUtils::getImagesDirectory());
    QString filename = QString::fromStdString(characterId + extension);
    QString targetPath = QDir(imagesDir).filePath(filename);

    QFile file(targetPath);
    if (!file.open(QIODevice::WriteOnly)) return std::nullopt;

    file.write(bytes);
    file.close();
    return targetPath.toStdString();
}

void ImageUtils::deleteCharacterImage(const std::string& imagePath) {
    if (imagePath.empty()) return;
    QFile file(QString::fromStdString(imagePath));
    if (file.exists()) {
        file.remove();
    }
}
