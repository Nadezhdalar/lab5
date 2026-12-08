#include "Handlers.h"
#include "ShopFacade.h"
#include "Command.h"
#include "LogEvent.h"
#include "LoggingProxy.h"
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>

void Handler::reportError(ShopFacade& facade, const std::string& errorMessage) const {
    std::cout << errorMessage << "\n";
    if (facade.getLogger()) {
        facade.getLogger()->log(LogEvent("ERROR", "ERROR", errorMessage));
    } else {
        LoggingProxy::log("ERROR", errorMessage);
    }
}

void SetLoggerHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    iss >> cmd;
    if (cmd == "set_logger") {
        std::string type, filename;
        if (!(iss >> type)) {
            reportError(facade_, "Ошибка формата. Используйте: set_logger <console|file|null> [filename]");
            return;
        }
        if (!(iss >> filename)) {
            filename = "shop.log";
        }
        facade_.setLoggerMode(type, filename);
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}

void SetFormatHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd;
    iss >> cmd;
    if (cmd == "set_format") {
        std::string format;
        if (!(iss >> format)) {
            reportError(facade_, "Ошибка формата. Используйте: set_format <text|json|csv>");
            return;
        }
        facade_.setLogFormat(format);
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}

void AddProductHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd, subcmd;
    iss >> cmd >> subcmd;
    if (cmd == "add" && subcmd == "product") {
        std::string firstWord;
        if (!(iss >> firstWord)) {
            reportError(facade_, "Ошибка формата. Используйте: add product [тип] <имя> <цена> <кол-во>");
            return;
        }

        std::string type = "electronics";
        std::string name;
        double price = 0.0;
        int qty = 0;
        double weight = -1.0;

       
        if (firstWord == "electronics" || firstWord == "clothing" || firstWord == "food") {
            type = firstWord;
            if (!(iss >> name >> price >> qty)) {
                reportError(facade_, "Ошибка формата. Используйте: add product <тип> <имя> <цена> <кол-во>");
                return;
            }
        } else {
            name = firstWord;
            if (!(iss >> price >> qty)) {
                reportError(facade_, "Ошибка формата. Используйте: add product <имя> <цена> <кол-во>");
                return;
            }
        }
        iss >> weight;
        facade_.addProduct(type, name, price, qty, weight);
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}

void ChangePriceHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd, subcmd;
    iss >> cmd >> subcmd;
    if (cmd == "change" && subcmd == "price") {
        std::string target;
        double newPrice = 0.0;
        if (!(iss >> target >> newPrice)) {
            reportError(facade_, "Ошибка формата. Используйте: change price <id|имя> <новая_цена>");
            return;
        }
       
        bool isNumber = !target.empty() && std::all_of(target.begin(), target.end(), ::isdigit);
        if (isNumber) {
            facade_.changePrice(std::stoi(target), newPrice);
        } else {
            facade_.changePrice(target, newPrice);
        }
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}


void CreateOrderHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd, subcmd;
    iss >> cmd >> subcmd;
    if (cmd == "create" && subcmd == "order") {
        std::string token;
        if (!(iss >> token)) {
            reportError(facade_, "Ошибка формата. Используйте: create order [клиент] <id1,id2> [доставка]");
            return;
        }

        std::string customer = "Client";
        std::string idsStr;
        std::string deliveryType = "pickup";
        std::vector<int> productIds;

      
        if (std::isdigit(static_cast<unsigned char>(token[0]))) {
            idsStr = token;
        } else {
            customer = token;
            iss >> idsStr;
        }

        if (!idsStr.empty()) {
            std::replace(idsStr.begin(), idsStr.end(), ',', ' ');
            std::istringstream idStream(idsStr);
            int id;
            while (idStream >> id) {
                productIds.push_back(id);
            }
        }
        if (iss >> deliveryType) {
          
        }

        facade_.createOrder(customer, productIds, deliveryType);
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}


void CancelOrderHandler::handle(const std::string& input) {
    std::istringstream iss(input);
    std::string cmd, subcmd;
    iss >> cmd >> subcmd;
    if (cmd == "cancel" && subcmd == "order") {
        int orderId = 0;
        if (!(iss >> orderId)) {
            reportError(facade_, "Ошибка формата. Используйте: cancel order <id>");
            return;
        }
        facade_.cancelOrder(orderId);
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}

void UndoHandler::handle(const std::string& input) {
    if (input == "undo" || input == "history") {
        history_.printHistory();
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}

void RedoHandler::handle(const std::string& input) {
    if (input == "redo") {
        std::cout << "Повтор команды недоступен. Всего команд в истории: " << history_.size() << "\n";
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    }
}

void StatusHandler::handle(const std::string& input) {
    if (input == "status") {
        facade_.getStatistics();
        return;
    }
    if (input == "show warehouse" || input == "list products") {
        facade_.listProducts();
        return;
    }
    if (input == "list orders") {
        facade_.listOrders();
        return;
    }
    if (nextHandler_ != nullptr) {
        nextHandler_->handle(input);
    } else {
        reportError(facade_, "Неизвестная команда: " + input);
    }
}
