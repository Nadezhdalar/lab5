#include "SaveShopCommand.h"
#include "ShopFacade.h"

SaveShopCommand::SaveShopCommand(ShopFacade& facade, const std::string& filename)
    : Command(facade), filename_(filename) {}

void SaveShopCommand::execute() {
    facade_.saveShop(filename_);
}

std::string SaveShopCommand::getName() const {
    return "save " + filename_;
}
