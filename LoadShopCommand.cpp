#include "LoadShopCommand.h"
#include "ShopFacade.h"

LoadShopCommand::LoadShopCommand(ShopFacade& facade, const std::string& filename)
    : Command(facade), filename_(filename) {}

void LoadShopCommand::execute() {
    facade_.loadShop(filename_);
}

std::string LoadShopCommand::getName() const {
    return "load " + filename_;
}
