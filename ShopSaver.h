#pragma once

#include "ShopSystem.h"
#include "ShopMemento.h"
#include <string>

class ShopSaver {
public:
    ShopSaver() = default;
    ~ShopSaver() = default;


    ShopSaver(const ShopSaver&) = delete;
    ShopSaver& operator=(const ShopSaver&) = delete;
    ShopSaver(ShopSaver&&) = delete;
    ShopSaver& operator=(ShopSaver&&) = delete;


    void save(const ShopSystem& system, const std::string& filename) const;
};
