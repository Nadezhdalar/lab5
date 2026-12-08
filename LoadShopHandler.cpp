#include "LoadShopHandler.h"
#include "LoadShopCommand.h"
#include "ShopFacade.h"
#include <sstream>
#include <exception>

void LoadShopHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    iss >> cmd;
    if (cmd == "load") {
        std::string filename;
        if (!(iss >> filename)) {
            reportError(facade_, "Usage: load <filename>");
            return;
        }
        try {
            LoadShopCommand command(facade_, filename);
            command.execute();
        } catch (const std::exception& e) {
            reportError(facade_, std::string("Load error: ") + e.what());
        }
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}
