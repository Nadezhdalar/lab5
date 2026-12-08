#pragma once

#include "Command.h"
#include <string>

class ShopFacade;

class SaveShopCommand : public Command {
private:
    std::string filename_;

public:
    SaveShopCommand(ShopFacade& facade, const std::string& filename);

    void execute() override;
    std::string getName() const override;

    const std::string& getFilename() const { return filename_; }
};
