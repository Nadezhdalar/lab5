#include "ShopMemento.h"

ShopMemento::ShopMemento()
    : version(1), checksum(0) {}

ShopMemento::ShopMemento(
    const std::vector<ProductData>& products,
    const std::vector<WarehouseStockData>& stock,
    const std::vector<OrderData>& orders,
    const std::vector<DiscountData>& discounts,
    const ShopSettingsData& settings,
    int ver,
    uint32_t crc
)
    : productsData(products),
      warehouseStock(stock),
      ordersData(orders),
      activeDiscounts(discounts),
      shopSettings(settings),
      version(ver),
      checksum(crc) {}

const std::vector<ProductData>& ShopMemento::getProductsData() const {
    return productsData;
}

const std::vector<WarehouseStockData>& ShopMemento::getWarehouseStock() const {
    return warehouseStock;
}

const std::vector<OrderData>& ShopMemento::getOrdersData() const {
    return ordersData;
}

const std::vector<DiscountData>& ShopMemento::getActiveDiscounts() const {
    return activeDiscounts;
}

const ShopSettingsData& ShopMemento::getShopSettings() const {
    return shopSettings;
}

int ShopMemento::getVersion() const {
    return version;
}

uint32_t ShopMemento::getChecksum() const {
    return checksum;
}

void ShopMemento::setChecksum(uint32_t crc) {
    checksum = crc;
}
