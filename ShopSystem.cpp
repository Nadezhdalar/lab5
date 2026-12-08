#include "ShopSystem.h"
#include "SaveFormat.h"
#include "Product.h"
#include "Order.h"
#include "Observers.h"
#include <iostream>
#include <map>

namespace {
    OrderStatus stringToOrderStatus(const std::string& str) {
        if (str == "Paid") return OrderStatus::Paid;
        if (str == "Shipped") return OrderStatus::Shipped;
        if (str == "Delivered") return OrderStatus::Delivered;
        if (str == "Cancelled") return OrderStatus::Cancelled;
        return OrderStatus::Pending;
    }

        std::unique_ptr<Product> createProductByCategory(const ProductData& pData, int quantity, int warehouseId) {
        Price price(pData.price);
        Quantity qty(quantity);
        Weight weight(pData.weight);
        std::unique_ptr<Product> prod;

        if (pData.category == "Smartphone") {
            prod = std::make_unique<Smartphone>(pData.id, pData.name, price, qty, weight);
        } else if (pData.category == "Laptop") {
            prod = std::make_unique<Laptop>(pData.id, pData.name, price, qty, weight);
        } else if (pData.category == "TShirt") {
            prod = std::make_unique<TShirt>(pData.id, pData.name, price, qty, weight);
        } else if (pData.category == "Jacket") {
            prod = std::make_unique<Jacket>(pData.id, pData.name, price, qty, weight);
        } else if (pData.category == "Milk") {
            prod = std::make_unique<Milk>(pData.id, pData.name, price, qty, weight);
        } else if (pData.category == "Bread") {
            prod = std::make_unique<Bread>(pData.id, pData.name, price, qty, weight);
        } else {
            prod = std::make_unique<Smartphone>(pData.id, pData.name, price, qty, weight);
        }

        prod->setWarehouseId(warehouseId);
        return prod;
    }

}

ShopSystem::ShopSystem(Warehouse& warehouse, OrderManager& orderManager)
    : warehouse_(warehouse), orderManager_(orderManager) {
    settings_.maxActiveOrders = orderManager_.getMaxActiveOrders();
}

ShopMemento ShopSystem::createMemento() const {
    std::vector<ProductData> productsData;
    std::vector<WarehouseStockData> warehouseStock;

    for (const auto& product : warehouse_) {
        ProductData pData;
        pData.id = product.getId();
        pData.name = product.getName();
        pData.category = product.getCategory();
        pData.price = static_cast<double>(product.getPrice());
        pData.weight = product.getWeight();
        pData.manufacturer = "Generic";
        if (!product.getExtraInfo().empty()) {
            pData.baseCharacteristics["extra"] = product.getExtraInfo();
        }
        productsData.push_back(pData);

        WarehouseStockData sData;
        sData.warehouseId = product.getWarehouseId();
        sData.productId = product.getId();
        sData.quantity = product.getQuantity();
        warehouseStock.push_back(sData);
    }

    std::vector<OrderData> ordersData;
    for (const auto& order : orderManager_.getOrders()) {
        if (!order) continue;

        OrderData oData;
        oData.id = order->getId();
        oData.customer = order->getCustomer();
        oData.status = statusToString(order->getStatus());
        oData.deliveryType = order->getDeliveryType();
        oData.createdAt = "2026-01-01";

        for (const auto& item : order->getItems()) {
            if (!item) continue;
            OrderItemData itemData;
            itemData.productId = item->getId();
            itemData.quantity = item->getQuantity();
            itemData.priceAtOrder = static_cast<double>(item->getPrice());
            oData.items.push_back(itemData);
        }

        ordersData.push_back(oData);
    }

    ShopSettingsData currentSettings = settings_;
    currentSettings.maxActiveOrders = orderManager_.getMaxActiveOrders();

    return ShopMemento(
        productsData,
        warehouseStock,
        ordersData,
        activeDiscounts_,
        currentSettings,
        SaveFormat::VERSION,
        0
    );
}

void ShopSystem::restore(const ShopMemento& memento) {

    warehouse_.clear();

    std::map<int, WarehouseStockData> stockMap;
    for (const auto& st : memento.getWarehouseStock()) {
        stockMap[st.productId] = st;
    }

    std::map<int, ProductData> productMap;
    for (const auto& pData : memento.getProductsData()) {
        productMap[pData.id] = pData;
        int qty = 0;
        int whId = 1;
        auto it = stockMap.find(pData.id);
        if (it != stockMap.end()) {
            qty = it->second.quantity;
            whId = it->second.warehouseId;
        }
        warehouse_.addProduct(createProductByCategory(pData, qty, whId));
    }


    std::vector<std::shared_ptr<Order>> restoredOrders;
    for (const auto& oData : memento.getOrdersData()) {
        std::vector<std::shared_ptr<Product>> orderItems;
        for (const auto& itemData : oData.items) {
            ProductData pInfo;
            auto pIt = productMap.find(itemData.productId);
            if (pIt != productMap.end()) {
                pInfo = pIt->second;
            } else {
                pInfo.id = itemData.productId;
                pInfo.name = "Product #" + std::to_string(itemData.productId);
                pInfo.category = "Smartphone";
                pInfo.weight = 0.2;
            }
            pInfo.price = itemData.priceAtOrder;
            auto itemPtr = std::shared_ptr<Product>(createProductByCategory(pInfo, itemData.quantity, 1));
            orderItems.push_back(itemPtr);
        }

        auto order = std::make_shared<Order>(oData.id, oData.customer, orderItems, oData.deliveryType);
        order->setStatus(stringToOrderStatus(oData.status));
        restoredOrders.push_back(order);
    }

    settings_ = memento.getShopSettings();
    orderManager_.setMaxActiveOrders(settings_.maxActiveOrders);
    orderManager_.replaceAllOrders(restoredOrders);

    activeDiscounts_ = memento.getActiveDiscounts();


    notifyObservers();
}

void ShopSystem::addDiscount(const DiscountData& discount) {
    activeDiscounts_.push_back(discount);
}

void ShopSystem::clearDiscounts() {
    activeDiscounts_.clear();
}

void ShopSystem::setSettings(const ShopSettingsData& settings) {
    settings_ = settings;
}

void ShopSystem::notifyObservers() {
    for (const auto& order : orderManager_.getOrders()) {
        if (order) {
            order->setStatus(order->getStatus());
        }
    }
    std::cout << "Observers notified." << std::endl;
}


