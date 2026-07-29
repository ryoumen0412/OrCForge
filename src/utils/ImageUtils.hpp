#ifndef IMAGEUTILS_HPP
#define IMAGEUTILS_HPP

/**
 * @file ImageUtils.hpp
 * @brief Image processing, validation, file caching, and Base64 conversion utility.
 */

#include <string>
#include <optional>

/**
 * @class ImageUtils
 * @brief Provides static methods for managing character avatar image files.
 *
 * Supports validation of supported formats (.jpg, .jpeg, .png, .gif, .bmp), copying avatars to
 * local application storage directories, deleting cached images, and Base64 encoding/decoding for JSON transport.
 */
class ImageUtils {
public:
    /**
     * @brief Validates if a file exists, has a supported image extension, and can be read by QImageReader.
     * @param filePath Absolute or relative path to image file.
     * @return True if valid readable image file.
     */
    static bool isValidImage(const std::string& filePath);

    /**
     * @brief Copies an external image file into the application's character images cache directory.
     * @param sourcePath Path to original image file.
     * @param characterId UUID string of character used as destination filename.
     * @return std::optional containing target file path if copy succeeded, std::nullopt otherwise.
     */
    static std::optional<std::string> saveCharacterImage(const std::string& sourcePath, const std::string& characterId);

    /**
     * @brief Reads a local image file and encodes its binary contents to a Base64 string.
     * @param imagePath Path to image file on disk.
     * @return std::optional containing Base64 string if read succeeded, std::nullopt otherwise.
     */
    static std::optional<std::string> imageToBase64(const std::string& imagePath);

    /**
     * @brief Decodes a Base64 string and writes the binary content to a local avatar image file.
     * @param base64Data Base64 encoded string data.
     * @param characterId Character UUID string used for naming target file.
     * @param extension Target file extension (default: ".png").
     * @return std::optional containing written file path if successful, std::nullopt otherwise.
     */
    static std::optional<std::string> base64ToImage(const std::string& base64Data, const std::string& characterId, const std::string& extension = ".png");

    /**
     * @brief Removes a character's cached avatar image file from disk if it exists.
     * @param imagePath File path of image to delete.
     */
    static void deleteCharacterImage(const std::string& imagePath);
};

#endif // IMAGEUTILS_HPP
