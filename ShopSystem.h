#pragma once

#include "ShopMemento.h"
#include "MementoData.h"
#include "Warehouse.h"
#include "OrderManager.h"
#include <vector>
#include <string>

class ShopSystem {
private:
    Warehouse& warehouse_;
    OrderManager& orderManager_;
    std::vector<DiscountData> activeDiscounts_;
    ShopSettingsData settings_;

public:
    ShopSystem(Warehouse& warehouse, OrderManager& orderManager);


    ShopMemento createMemento() const;
    void restore(const ShopMemento& memento);


    void notifyObservers();


    void addDiscount(const DiscountData& discount);
    void clearDiscounts();
    const std::vector<DiscountData>& getActiveDiscounts() const { return activeDiscounts_; }

    void setSettings(const ShopSettingsData& settings);
    const ShopSettingsData& getSettings() const { return settings_; }

    Warehouse& getWarehouse() { return warehouse_; }
    const Warehouse& getWarehouse() const { return warehouse_; }

    OrderManager& getOrderManager() { return orderManager_; }
    const OrderManager& getOrderManager() const { return orderManager_; }
};
