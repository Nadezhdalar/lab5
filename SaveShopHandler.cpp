#include "SaveShopHandler.h"
#include "SaveShopCommand.h"
#include "ShopFacade.h"
#include <sstream>
#include <exception>

void SaveShopHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    iss >> cmd;
    if (cmd == "save") {
        std::string filename;
        if (!(iss >> filename)) {
            reportError(facade_, "Usage: save <filename>");
            return;
        }
        try {
            SaveShopCommand command(facade_, filename);
            command.execute();
        } catch (const std::exception& e) {
            reportError(facade_, std::string("Save error: ") + e.what());
        }
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}
