#include "ShopLoader.h"
#include "DtoSerializer.h"
#include "FileValidator.h"
#include "SaveFormat.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>

namespace {
    void skipSpaces(const std::string& s, size_t& pos) {
        while (pos < s.size() && std::isspace(static_cast<unsigned char>(s[pos]))) {
            ++pos;
        }
    }

    std::string extractSection(const std::string& json, const std::string& key, char openBracket, char closeBracket) {
        std::string pattern = "\"" + key + "\"";
        size_t pos = json.find(pattern);
        if (pos == std::string::npos) {
            throw std::runtime_error("Missing section: " + key);
        }
        pos += pattern.size();
        skipSpaces(json, pos);
        if (pos >= json.size() || json[pos] != ':') {
            throw std::runtime_error("Expected ':' after: " + key);
        }
        ++pos;
        skipSpaces(json, pos);
        if (pos >= json.size() || json[pos] != openBracket) {
            throw std::runtime_error("Invalid section format: " + key);
        }

        int depth = 0;
        size_t start = pos;
        bool inString = false;
        while (pos < json.size()) {
            char c = json[pos];
            if (c == '"' && (pos == 0 || json[pos - 1] != '\\')) {
                inString = !inString;
            } else if (!inString) {
                if (c == openBracket) ++depth;
                else if (c == closeBracket) {
                    --depth;
                    if (depth == 0) {
                        return json.substr(start, pos - start + 1);
                    }
                }
            }
            ++pos;
        }
        throw std::runtime_error("Unclosed section: " + key);
    }

    std::vector<std::string> splitObjectsInArray(const std::string& arrayJson) {
        std::vector<std::string> items;
        size_t pos = 1;
        while (pos < arrayJson.size()) {
            skipSpaces(arrayJson, pos);
            if (pos >= arrayJson.size() || arrayJson[pos] == ']') break;
            if (arrayJson[pos] == ',') {
                ++pos;
                continue;
            }
            if (arrayJson[pos] != '{') {
                throw std::runtime_error("Expected object in array");
            }
            int depth = 0;
            size_t start = pos;
            bool inString = false;
            while (pos < arrayJson.size()) {
                char c = arrayJson[pos];
                if (c == '"' && (pos == 0 || arrayJson[pos - 1] != '\\')) {
                    inString = !inString;
                } else if (!inString) {
                    if (c == '{') ++depth;
                    else if (c == '}') {
                        --depth;
                        if (depth == 0) {
                            items.push_back(arrayJson.substr(start, pos - start + 1));
                            ++pos;
                            break;
                        }
                    }
                }
                ++pos;
            }
            if (depth != 0) {
                throw std::runtime_error("Unclosed object in array");
            }
        }
        return items;
    }

    ShopMemento deserializeMemento(const std::string& json, int version, uint32_t checksum) {
        if (json.empty() || json.front() != '{' || json.back() != '}') {
            throw std::runtime_error("Invalid root JSON object");
        }

        std::vector<ProductData> products;
        for (const auto& obj : splitObjectsInArray(extractSection(json, "productsData", '[', ']'))) {
            products.push_back(DtoSerializer::deserializeProductData(obj));
        }

        std::vector<WarehouseStockData> stock;
        for (const auto& obj : splitObjectsInArray(extractSection(json, "warehouseStock", '[', ']'))) {
            stock.push_back(DtoSerializer::deserializeWarehouseStockData(obj));
        }

        std::vector<OrderData> orders;
        for (const auto& obj : splitObjectsInArray(extractSection(json, "ordersData", '[', ']'))) {
            orders.push_back(DtoSerializer::deserializeOrderData(obj));
        }

        std::vector<DiscountData> discounts;
        for (const auto& obj : splitObjectsInArray(extractSection(json, "activeDiscounts", '[', ']'))) {
            discounts.push_back(DtoSerializer::deserializeDiscountData(obj));
        }

        std::string settingsRaw = extractSection(json, "shopSettings", '{', '}');
        ShopSettingsData settings = DtoSerializer::deserializeShopSettingsData(settingsRaw);

        return ShopMemento(products, stock, orders, discounts, settings, version, checksum);
    }
}

ShopMemento ShopLoader::load(const std::string& filename) const {
    if (!FileValidator::validate(filename)) {
        throw std::runtime_error("Validation failed: " + filename);
    }

    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::string signatureLine;
    std::string versionLine;
    std::string checksumLine;

    if (!std::getline(inFile, signatureLine) ||
        !std::getline(inFile, versionLine) ||
        !std::getline(inFile, checksumLine)) {
        throw std::runtime_error("Failed to read header: " + filename);
    }

    if (!signatureLine.empty() && signatureLine.back() == '\r') signatureLine.pop_back();
    if (!versionLine.empty() && versionLine.back() == '\r') versionLine.pop_back();
    if (!checksumLine.empty() && checksumLine.back() == '\r') checksumLine.pop_back();

    if (signatureLine != SaveFormat::SIGNATURE) {
        throw std::runtime_error("Invalid signature: " + filename);
    }

    int version = 0;
    uint32_t checksum = 0;
    try {
        version = std::stoi(versionLine);
        checksum = static_cast<uint32_t>(std::stoul(checksumLine, nullptr, 16));
    } catch (...) {
        throw std::runtime_error("Invalid header numbers: " + filename);
    }

    if (version != SaveFormat::VERSION) {
        throw std::runtime_error("Unsupported version: " + filename);
    }

    std::ostringstream bodyStream;
    bodyStream << inFile.rdbuf();
    if (inFile.bad()) {
        throw std::runtime_error("Read failed: " + filename);
    }

    std::string jsonBody = bodyStream.str();
    if (FileValidator::calculateCRC32(jsonBody) != checksum) {
        throw std::runtime_error("Checksum mismatch: " + filename);
    }

    return deserializeMemento(jsonBody, version, checksum);
}
