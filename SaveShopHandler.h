#pragma once

#include "Handlers.h"
#include <string>

class ShopFacade;

class SaveShopHandler : public Handler {
private:
    ShopFacade& facade_;

public:
    explicit SaveShopHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};
