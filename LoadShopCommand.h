#pragma once

#include "Command.h"
#include <string>

class ShopFacade;

class LoadShopCommand : public Command {
private:
    std::string filename_;

public:
    LoadShopCommand(ShopFacade& facade, const std::string& filename);

    void execute() override;
    std::string getName() const override;

    const std::string& getFilename() const { return filename_; }
};
