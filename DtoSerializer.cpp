#include "DtoSerializer.h"
#include <sstream>
#include <stdexcept>
#include <cctype>

namespace {

    void skipSpaces(const std::string& s, size_t& pos) {
        while (pos < s.size() && std::isspace(static_cast<unsigned char>(s[pos]))) {
            ++pos;
        }
    }

    size_t findValueStart(const std::string& json, const std::string& key) {
        std::string pattern = "\"" + key + "\"";
        size_t pos = json.find(pattern);
        if (pos == std::string::npos) {
            throw std::runtime_error("Missing field: " + key);
        }
        pos += pattern.size();
        skipSpaces(json, pos);
        if (pos >= json.size() || json[pos] != ':') {
            throw std::runtime_error("Expected ':' after: " + key);
        }
        ++pos;
        skipSpaces(json, pos);
        if (pos >= json.size()) {
            throw std::runtime_error("Empty value: " + key);
        }
        return pos;
    }

    std::string readStringField(const std::string& json, const std::string& key) {
        size_t pos = findValueStart(json, key);
        if (json[pos] != '"') {
            throw std::runtime_error("Expected string: " + key);
        }
        ++pos;
        std::string raw;
        bool closed = false;
        while (pos < json.size()) {
            if (json[pos] == '\\' && pos + 1 < json.size()) {
                raw += json[pos];
                raw += json[pos + 1];
                pos += 2;
            } else if (json[pos] == '"') {
                closed = true;
                break;
            } else {
                raw += json[pos];
                ++pos;
            }
        }
        if (!closed) {
            throw std::runtime_error("Unclosed string: " + key);
        }
        return DtoSerializer::unescapeJson(raw);
    }

    int readIntField(const std::string& json, const std::string& key) {
        size_t pos = findValueStart(json, key);
        size_t start = pos;
        if (json[pos] == '-') ++pos;
        if (pos >= json.size() || !std::isdigit(static_cast<unsigned char>(json[pos]))) {
            throw std::runtime_error("Expected int: " + key);
        }
        while (pos < json.size() && std::isdigit(static_cast<unsigned char>(json[pos]))) {
            ++pos;
        }
        try {
            return std::stoi(json.substr(start, pos - start));
        } catch (...) {
            throw std::runtime_error("Invalid int: " + key);
        }
    }

    double readDoubleField(const std::string& json, const std::string& key) {
        size_t pos = findValueStart(json, key);
        size_t start = pos;
        if (json[pos] == '-') ++pos;
        bool hasDigit = false;
        while (pos < json.size() && (std::isdigit(static_cast<unsigned char>(json[pos])) || json[pos] == '.')) {
            if (std::isdigit(static_cast<unsigned char>(json[pos]))) hasDigit = true;
            ++pos;
        }
        if (!hasDigit) {
            throw std::runtime_error("Expected number: " + key);
        }
        try {
            return std::stod(json.substr(start, pos - start));
        } catch (...) {
            throw std::runtime_error("Invalid number: " + key);
        }
    }

    bool readBoolField(const std::string& json, const std::string& key) {
        size_t pos = findValueStart(json, key);
        if (json.compare(pos, 4, "true") == 0) return true;
        if (json.compare(pos, 5, "false") == 0) return false;
        throw std::runtime_error("Expected bool: " + key);
    }

    std::string readArrayRaw(const std::string& json, const std::string& key) {
        size_t pos = findValueStart(json, key);
        if (json[pos] != '[') {
            throw std::runtime_error("Expected array: " + key);
        }
        int depth = 0;
        size_t start = pos;
        while (pos < json.size()) {
            if (json[pos] == '[') ++depth;
            else if (json[pos] == ']') {
                --depth;
                if (depth == 0) return json.substr(start, pos - start + 1);
            }
            ++pos;
        }
        throw std::runtime_error("Unclosed array: " + key);
    }

    std::string readObjectRaw(const std::string& json, const std::string& key) {
        size_t pos = findValueStart(json, key);
        if (json[pos] != '{') {
            throw std::runtime_error("Expected object: " + key);
        }
        int depth = 0;
        size_t start = pos;
        while (pos < json.size()) {
            if (json[pos] == '{') ++depth;
            else if (json[pos] == '}') {
                --depth;
                if (depth == 0) return json.substr(start, pos - start + 1);
            }
            ++pos;
        }
        throw std::runtime_error("Unclosed object: " + key);
    }

}

namespace DtoSerializer {

    std::string escapeJson(const std::string& str) {
        std::string out;
        for (char c : str) {
            switch (c) {
                case '"': out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\n': out += "\\n"; break;
                case '\r': out += "\\r"; break;
                case '\t': out += "\\t"; break;
                default: out += c; break;
            }
        }
        return out;
    }

    std::string unescapeJson(const std::string& str) {
        std::string out;
        for (size_t i = 0; i < str.size(); ++i) {
            if (str[i] == '\\' && i + 1 < str.size()) {
                char next = str[i + 1];
                if (next == '"') { out += '"'; ++i; }
                else if (next == '\\') { out += '\\'; ++i; }
                else if (next == 'n') { out += '\n'; ++i; }
                else if (next == 'r') { out += '\r'; ++i; }
                else if (next == 't') { out += '\t'; ++i; }
                else { out += str[i]; }
            } else {
                out += str[i];
            }
        }
        return out;
    }

    std::string serializeProductData(const ProductData& data) {
        std::ostringstream oss;
        oss << "{"
            << "\"id\":" << data.id << ","
            << "\"name\":\"" << escapeJson(data.name) << "\","
            << "\"category\":\"" << escapeJson(data.category) << "\","
            << "\"price\":" << data.price << ","
            << "\"weight\":" << data.weight << ","
            << "\"manufacturer\":\"" << escapeJson(data.manufacturer) << "\","
            << "\"baseCharacteristics\":{";
        bool first = true;
        for (const auto& kv : data.baseCharacteristics) {
            if (!first) oss << ",";
            oss << "\"" << escapeJson(kv.first) << "\":\"" << escapeJson(kv.second) << "\"";
            first = false;
        }
        oss << "}}";
        return oss.str();
    }

    ProductData deserializeProductData(const std::string& json) {
        ProductData data;
        data.id = readIntField(json, "id");
        data.name = readStringField(json, "name");
        data.category = readStringField(json, "category");
        data.price = readDoubleField(json, "price");
        data.weight = readDoubleField(json, "weight");
        data.manufacturer = readStringField(json, "manufacturer");

        std::string charsObj = readObjectRaw(json, "baseCharacteristics");
        size_t pos = 1;
        while (pos < charsObj.size()) {
            skipSpaces(charsObj, pos);
            if (pos >= charsObj.size() || charsObj[pos] == '}') break;
            if (charsObj[pos] == ',') { ++pos; continue; }
            if (charsObj[pos] != '"') {
                throw std::runtime_error("Invalid baseCharacteristics");
            }
            ++pos;
            size_t keyEnd = charsObj.find('"', pos);
            if (keyEnd == std::string::npos) throw std::runtime_error("Unclosed key");
            std::string k = unescapeJson(charsObj.substr(pos, keyEnd - pos));
            pos = keyEnd + 1;
            skipSpaces(charsObj, pos);
            if (pos >= charsObj.size() || charsObj[pos] != ':') throw std::runtime_error("Expected ':'");
            ++pos;
            skipSpaces(charsObj, pos);
            if (pos >= charsObj.size() || charsObj[pos] != '"') throw std::runtime_error("Expected string value");
            ++pos;
            size_t valEnd = charsObj.find('"', pos);
            if (valEnd == std::string::npos) throw std::runtime_error("Unclosed value");
            std::string v = unescapeJson(charsObj.substr(pos, valEnd - pos));
            pos = valEnd + 1;
            data.baseCharacteristics[k] = v;
        }
        return data;
    }

    std::string serializeWarehouseStockData(const WarehouseStockData& data) {
        std::ostringstream oss;
        oss << "{"
            << "\"warehouseId\":" << data.warehouseId << ","
            << "\"productId\":" << data.productId << ","
            << "\"quantity\":" << data.quantity
            << "}";
        return oss.str();
    }

    WarehouseStockData deserializeWarehouseStockData(const std::string& json) {
        WarehouseStockData data;
        data.warehouseId = readIntField(json, "warehouseId");
        data.productId = readIntField(json, "productId");
        data.quantity = readIntField(json, "quantity");
        return data;
    }

    std::string serializeOrderItemData(const OrderItemData& data) {
        std::ostringstream oss;
        oss << "{"
            << "\"productId\":" << data.productId << ","
            << "\"quantity\":" << data.quantity << ","
            << "\"priceAtOrder\":" << data.priceAtOrder
            << "}";
        return oss.str();
    }

    OrderItemData deserializeOrderItemData(const std::string& json) {
        OrderItemData data;
        data.productId = readIntField(json, "productId");
        data.quantity = readIntField(json, "quantity");
        data.priceAtOrder = readDoubleField(json, "priceAtOrder");
        return data;
    }

    std::string serializeOrderData(const OrderData& data) {
        std::ostringstream oss;
        oss << "{"
            << "\"id\":" << data.id << ","
            << "\"customer\":\"" << escapeJson(data.customer) << "\","
            << "\"items\":[";
        for (size_t i = 0; i < data.items.size(); ++i) {
            if (i > 0) oss << ",";
            oss << serializeOrderItemData(data.items[i]);
        }
        oss << "],"
            << "\"status\":\"" << escapeJson(data.status) << "\","
            << "\"deliveryType\":\"" << escapeJson(data.deliveryType) << "\","
            << "\"appliedDiscounts\":[";
        for (size_t i = 0; i < data.appliedDiscounts.size(); ++i) {
            if (i > 0) oss << ",";
            oss << "\"" << escapeJson(data.appliedDiscounts[i]) << "\"";
        }
        oss << "],"
            << "\"createdAt\":\"" << escapeJson(data.createdAt) << "\""
            << "}";
        return oss.str();
    }

    OrderData deserializeOrderData(const std::string& json) {
        OrderData data;
        data.id = readIntField(json, "id");
        data.customer = readStringField(json, "customer");
        data.status = readStringField(json, "status");
        data.deliveryType = readStringField(json, "deliveryType");
        data.createdAt = readStringField(json, "createdAt");

        std::string itemsArr = readArrayRaw(json, "items");
        size_t pos = 1;
        while (pos < itemsArr.size()) {
            skipSpaces(itemsArr, pos);
            if (pos >= itemsArr.size() || itemsArr[pos] == ']') break;
            if (itemsArr[pos] == ',') { ++pos; continue; }
            if (itemsArr[pos] != '{') throw std::runtime_error("Invalid order item");
            int depth = 0;
            size_t start = pos;
            while (pos < itemsArr.size()) {
                if (itemsArr[pos] == '{') ++depth;
                else if (itemsArr[pos] == '}') {
                    --depth;
                    if (depth == 0) {
                        data.items.push_back(deserializeOrderItemData(itemsArr.substr(start, pos - start + 1)));
                        ++pos;
                        break;
                    }
                }
                ++pos;
            }
        }

        std::string discArr = readArrayRaw(json, "appliedDiscounts");
        pos = 1;
        while (pos < discArr.size()) {
            skipSpaces(discArr, pos);
            if (pos >= discArr.size() || discArr[pos] == ']') break;
            if (discArr[pos] == ',') { ++pos; continue; }
            if (discArr[pos] != '"') throw std::runtime_error("Invalid discount item");
            ++pos;
            size_t endStr = discArr.find('"', pos);
            if (endStr == std::string::npos) throw std::runtime_error("Unclosed discount string");
            data.appliedDiscounts.push_back(unescapeJson(discArr.substr(pos, endStr - pos)));
            pos = endStr + 1;
        }

        return data;
    }

    std::string serializeDiscountData(const DiscountData& data) {
        std::ostringstream oss;
        oss << "{"
            << "\"type\":\"" << escapeJson(data.type) << "\","
            << "\"percent\":" << data.percent << ","
            << "\"cashbackRate\":" << data.cashbackRate << ","
            << "\"isActive\":" << (data.isActive ? "true" : "false") << ","
            << "\"validUntil\":\"" << escapeJson(data.validUntil) << "\""
            << "}";
        return oss.str();
    }

    DiscountData deserializeDiscountData(const std::string& json) {
        DiscountData data;
        data.type = readStringField(json, "type");
        data.percent = readDoubleField(json, "percent");
        data.cashbackRate = readDoubleField(json, "cashbackRate");
        data.isActive = readBoolField(json, "isActive");
        data.validUntil = readStringField(json, "validUntil");
        return data;
    }

    std::string serializeShopSettingsData(const ShopSettingsData& data) {
        std::ostringstream oss;
        oss << "{"
            << "\"maxActiveOrders\":" << data.maxActiveOrders << ","
            << "\"warehouseLoadLimit\":" << data.warehouseLoadLimit << ","
            << "\"defaultDeliveryType\":\"" << escapeJson(data.defaultDeliveryType) << "\","
            << "\"region\":\"" << escapeJson(data.region) << "\","
            << "\"vatRate\":" << data.vatRate
            << "}";
        return oss.str();
    }

    ShopSettingsData deserializeShopSettingsData(const std::string& json) {
        ShopSettingsData data;
        data.maxActiveOrders = readIntField(json, "maxActiveOrders");
        data.warehouseLoadLimit = readIntField(json, "warehouseLoadLimit");
        data.defaultDeliveryType = readStringField(json, "defaultDeliveryType");
        data.region = readStringField(json, "region");
        data.vatRate = readDoubleField(json, "vatRate");
        return data;
    }

}
