#pragma once

#include "MementoData.h"
#include <vector>
#include <string>
#include <cstdint>

class ShopMemento {
private:
    std::vector<ProductData> productsData;
    std::vector<WarehouseStockData> warehouseStock;
    std::vector<OrderData> ordersData;
    std::vector<DiscountData> activeDiscounts;
    ShopSettingsData shopSettings;
    int version;
    uint32_t checksum;

public:
    ShopMemento();

    ShopMemento(
        const std::vector<ProductData>& products,
        const std::vector<WarehouseStockData>& stock,
        const std::vector<OrderData>& orders,
        const std::vector<DiscountData>& discounts,
        const ShopSettingsData& settings,
        int ver = 1,
        uint32_t crc = 0
    );

    const std::vector<ProductData>& getProductsData() const;
    const std::vector<WarehouseStockData>& getWarehouseStock() const;
    const std::vector<OrderData>& getOrdersData() const;
    const std::vector<DiscountData>& getActiveDiscounts() const;
    const ShopSettingsData& getShopSettings() const;
    int getVersion() const;
    uint32_t getChecksum() const;


    void setChecksum(uint32_t crc);
};