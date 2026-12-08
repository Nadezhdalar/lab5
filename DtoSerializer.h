#pragma once

#include "MementoData.h"
#include <string>

namespace DtoSerializer {

    
    std::string escapeJson(const std::string& str);
    std::string unescapeJson(const std::string& str);

    std::string serializeProductData(const ProductData& data);
    std::string serializeWarehouseStockData(const WarehouseStockData& data);
    std::string serializeOrderItemData(const OrderItemData& data);
    std::string serializeOrderData(const OrderData& data);
    std::string serializeDiscountData(const DiscountData& data);
    std::string serializeShopSettingsData(const ShopSettingsData& data);

   
    ProductData deserializeProductData(const std::string& json);
    WarehouseStockData deserializeWarehouseStockData(const std::string& json);
    OrderItemData deserializeOrderItemData(const std::string& json);
    OrderData deserializeOrderData(const std::string& json);
    DiscountData deserializeDiscountData(const std::string& json);
    ShopSettingsData deserializeShopSettingsData(const std::string& json);

}
