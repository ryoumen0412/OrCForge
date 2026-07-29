#ifndef BASE64JSONEXPORTER_HPP
#define BASE64JSONEXPORTER_HPP

/**
 * @file Base64JsonExporter.hpp
 * @brief Exporter and importer utility for serializing character rosters to portable JSON with embedded Base64 avatar images.
 */

#include <vector>
#include <string>
#include "../domain/Character.hpp"
#include "SQLiteRepository.hpp"

/**
 * @class Base64JsonExporter
 * @brief Utility class providing static export and import methods for character JSON files.
 *
 * Export format embeds local character avatar images directly as Base64 encoded strings
 * (`image_base64`), making exported files completely self-contained and portable across systems.
 */
class Base64JsonExporter {
public:
    /**
     * @brief Exports a list of characters to an indented JSON file.
     * @param characters Vector of Character objects to serialize.
     * @param filePath Target destination file path on disk.
     * @return True if file was successfully written, false on error.
     */
    static bool exportToFile(const std::vector<Character>& characters, const std::string& filePath);

    /**
     * @brief Reads a JSON file, decodes embedded Base64 images, and imports characters into a repository.
     * @param filePath Path to JSON file to read.
     * @param repo Target SQLiteRepository to save imported character entities into.
     * @return True if file was successfully read and parsed, false on error.
     */
    static bool importFromFile(const std::string& filePath, SQLiteRepository& repo);
};

#endif // BASE64JSONEXPORTER_HPP
