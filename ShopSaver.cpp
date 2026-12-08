#include "ShopSaver.h"
#include "DtoSerializer.h"
#include "FileValidator.h"
#include "SaveFormat.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

namespace {
    std::string serializeMementoBody(const ShopMemento& memento) {
        std::ostringstream oss;
        oss << "{";

        oss << "\"productsData\":[";
        const auto& products = memento.getProductsData();
        for (size_t i = 0; i < products.size(); ++i) {
            if (i > 0) oss << ",";
            oss << DtoSerializer::serializeProductData(products[i]);
        }
        oss << "],";

        oss << "\"warehouseStock\":[";
        const auto& stock = memento.getWarehouseStock();
        for (size_t i = 0; i < stock.size(); ++i) {
            if (i > 0) oss << ",";
            oss << DtoSerializer::serializeWarehouseStockData(stock[i]);
        }
        oss << "],";

        oss << "\"ordersData\":[";
        const auto& orders = memento.getOrdersData();
        for (size_t i = 0; i < orders.size(); ++i) {
            if (i > 0) oss << ",";
            oss << DtoSerializer::serializeOrderData(orders[i]);
        }
        oss << "],";

        oss << "\"activeDiscounts\":[";
        const auto& discounts = memento.getActiveDiscounts();
        for (size_t i = 0; i < discounts.size(); ++i) {
            if (i > 0) oss << ",";
            oss << DtoSerializer::serializeDiscountData(discounts[i]);
        }
        oss << "],";

        oss << "\"shopSettings\":"
            << DtoSerializer::serializeShopSettingsData(memento.getShopSettings());

        oss << "}";
        return oss.str();
    }
}

void ShopSaver::save(const ShopSystem& system, const std::string& filename) const {
    ShopMemento memento = system.createMemento();
    std::string jsonBody = serializeMementoBody(memento);

    uint32_t crc = FileValidator::calculateCRC32(jsonBody);
    memento.setChecksum(crc);

    std::ofstream outFile(filename, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    outFile << SaveFormat::SIGNATURE << "\n"
            << memento.getVersion() << "\n"
            << std::uppercase << std::hex << std::setw(8) << std::setfill('0') << crc << std::dec << "\n"
            << jsonBody;

    outFile.flush();
    if (!outFile.good() || outFile.fail()) {
        throw std::runtime_error("Write failed: " + filename);
    }
}
