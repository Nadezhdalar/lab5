#pragma once

#include <string>
#include <vector>
#include <map>


struct ProductData {
    int id = 0;
    std::string name;
    std::string category;
    double price = 0.0;
    double weight = 0.0;
    std::string manufacturer;
    std::map<std::string, std::string> baseCharacteristics;
};


struct WarehouseStockData {
    int warehouseId = 0;
    int productId = 0;
    int quantity = 0;
};


struct OrderItemData {
    int productId = 0;
    int quantity = 0;
    double priceAtOrder = 0.0;
};


struct OrderData {
    int id = 0;
    std::string customer;
    std::vector<OrderItemData> items;
    std::string status;
    std::string deliveryType;
    std::vector<std::string> appliedDiscounts;
    std::string createdAt;
};


struct DiscountData {
    std::string type;
    double percent = 0.0;
    double cashbackRate = 0.0;
    bool isActive = false;
    std::string validUntil;
};


struct ShopSettingsData {
    int maxActiveOrders = 100;
    int warehouseLoadLimit = 1000;
    std::string defaultDeliveryType = "standard";
    std::string region = "RU";
    double vatRate = 20.0;
};