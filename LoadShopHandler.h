#pragma once

#include "Handlers.h"
#include <string>

class ShopFacade;

class LoadShopHandler : public Handler {
private:
    ShopFacade& facade_;

public:
    explicit LoadShopHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};
