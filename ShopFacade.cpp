#include "ShopFacade.h"
#include "LoggingProxy.h"
#include "Warehouse.h"
#include "ShopMediator.h"
#include "Command.h"
#include "Handlers.h"
#include "Product.h"
#include "Order.h"
#include "LogEvent.h"
#include "ConsoleLogger.h"
#include "LogFormatters.h"
#include "ShopSystem.h"
#include "ShopSaver.h"
#include "ShopLoader.h"
#include "SaveShopHandler.h"
#include "LoadShopHandler.h"
#include <iostream>
#include <sstream>

ShopFacade::ShopFacade(Warehouse& warehouse, ShopMediator& mediator, std::shared_ptr<ILogger> logger)
    : warehouse_(warehouse),
      mediator_(mediator),
      logger_(std::move(logger)),
      history_(std::make_unique<CommandHistory>()) {

    if (!logger_) {
        logger_ = std::make_shared<LoggingProxy>(
            std::make_unique<ConsoleLogger>(std::make_unique<TextFormatter>()),
            std::make_unique<TextFormatter>()
        );
    }
    warehouse_.setLogger(logger_);

    auto h0_logger = std::make_unique<SetLoggerHandler>(*this);
    auto h0_format = std::make_unique<SetFormatHandler>(*this);
    auto h1 = std::make_unique<AddProductHandler>(*this);
    auto h2 = std::make_unique<ChangePriceHandler>(*this);
    auto h3 = std::make_unique<CreateOrderHandler>(*this);
    auto h4 = std::make_unique<CancelOrderHandler>(*this);
    auto h5 = std::make_unique<UndoHandler>(*history_);
    auto h6 = std::make_unique<RedoHandler>(*history_);
    auto h7 = std::make_unique<StatusHandler>(*this);
    auto h8 = std::make_unique<SaveShopHandler>(*this);
    auto h9 = std::make_unique<LoadShopHandler>(*this);

    h8->setNext(std::move(h9));
    h7->setNext(std::move(h8));
    h6->setNext(std::move(h7));
    h5->setNext(std::move(h6));
    h4->setNext(std::move(h5));
    h3->setNext(std::move(h4));
    h2->setNext(std::move(h3));
    h1->setNext(std::move(h2));
    h0_format->setNext(std::move(h1));
    h0_logger->setNext(std::move(h0_format));

    chainHead_ = std::move(h0_logger);
}

ShopFacade::~ShopFacade() = default;

void ShopFacade::setLoggerMode(const std::string& type, const std::string& filename) {
    auto proxy = std::dynamic_pointer_cast<LoggingProxy>(logger_);
    if (proxy) {
        if (!proxy->setLoggerFromString(type, filename) && logger_) {
            logger_->log(LogEvent("ERROR", "ERROR", "Неизвестный тип логгера: " + type));
        }
    }
}

void ShopFacade::setLogFormat(const std::string& format) {
    auto proxy = std::dynamic_pointer_cast<LoggingProxy>(logger_);
    if (proxy) {
        if (!proxy->setFormatterFromString(format) && logger_) {
            logger_->log(LogEvent("ERROR", "ERROR", "Неизвестный формат логирования: " + format));
        }
    }
}

void ShopFacade::addProduct(const std::string& type, const std::string& name, double price, int quantity, double weight) {
    int nextId = static_cast<int>(warehouse_.size()) + 1;
    double w = (weight > 0.0) ? weight : 0.5;
    std::unique_ptr<Product> prod;

    if (type == "clothing" || type == "tshirt") {
        prod = std::make_unique<TShirt>(nextId, name, Price(static_cast<int>(price)), Quantity(quantity), Weight(w));
    } else if (type == "food" || type == "milk") {
        prod = std::make_unique<Milk>(nextId, name, Price(static_cast<int>(price)), Quantity(quantity), Weight(w));
    } else {
        prod = std::make_unique<Smartphone>(nextId, name, Price(static_cast<int>(price)), Quantity(quantity), Weight(w));
    }

    warehouse_.addProduct(std::move(prod));
}

void ShopFacade::changePrice(int productId, double newPrice) {
    warehouse_.changePrice(productId, newPrice);
}

void ShopFacade::changePrice(const std::string& productName, double newPrice) {
    for (const auto& product : warehouse_) {
        if (product.getName() == productName) {
            warehouse_.changePrice(product.getId(), newPrice);
            return;
        }
    }
    if (logger_) {
        logger_->log(LogEvent("ERROR", "ERROR", "Товар " + productName + " не найден для смены цены"));
    }
}

void ShopFacade::changeQuantity(int productId, int delta) {
    warehouse_.changeQuantity(productId, delta);
}

void ShopFacade::moveProduct(int productId, int newWarehouseId) {
    warehouse_.moveProduct(productId, newWarehouseId);
}

void ShopFacade::removeProduct(int productId) {
    warehouse_.removeProduct(productId);
}

void ShopFacade::listProducts() const {
    std::cout << warehouse_ << "\n";
}

void ShopFacade::createOrder(const std::string& customer, const std::vector<int>& productIds, const std::string& deliveryType) {
    mediator_.createOrder(customer, productIds, deliveryType);
}

void ShopFacade::cancelOrder(int orderId) {
    mediator_.cancelOrder(orderId);
}

void ShopFacade::confirmPayment(int orderId) {
    mediator_.confirmPayment(orderId);
}

void ShopFacade::shipOrder(int orderId) {
    mediator_.shipOrder(orderId);
}

void ShopFacade::listOrders() const {
    mediator_.listOrders();
}

void ShopFacade::getStatistics() const {
    mediator_.getStatistics();
}

void ShopFacade::executeCommand(std::unique_ptr<Command> cmd) {
    if (cmd != nullptr) {
        cmd->execute();
        history_->push(std::move(cmd));
    }
}

void ShopFacade::processInput(const std::string& input) {
    if (input.empty()) {
        return;
    }

    if (logger_) {
        logger_->log(LogEvent("INFO", "USER", input));
    }

    std::istringstream iss(input);
    std::string w1, w2;
    iss >> w1 >> w2;

    if (w1 == "ship" && w2 == "order") {
        int id = 0;
        if (iss >> id) {
            shipOrder(id);
            return;
        }
    }
    if (w1 == "pay" && w2 == "order") {
        int id = 0;
        if (iss >> id) {
            confirmPayment(id);
            return;
        }
    }

    if (chainHead_ != nullptr) {
        chainHead_->handle(input);
    }
}

void ShopFacade::saveShop(const std::string& filename) {
    if (!shopSystem_) {
        throw std::runtime_error("ShopSystem is not attached");
    }
    ShopSaver saver;
    saver.save(*shopSystem_, filename);
    if (logger_) {
        logger_->log(LogEvent("INFO", "SAVE", "Saved shop state to " + filename));
    } else {
        LoggingProxy::log("SAVE", "Saved shop state to " + filename);
    }
    std::cout << "Saved: " << filename << "\n";
}

void ShopFacade::loadShop(const std::string& filename) {
    if (!shopSystem_) {
        throw std::runtime_error("ShopSystem is not attached");
    }
    ShopLoader loader;
    ShopMemento memento = loader.load(filename);
    shopSystem_->restore(memento);
    if (logger_) {
        logger_->log(LogEvent("INFO", "LOAD", "Loaded shop state from " + filename));
    } else {
        LoggingProxy::log("LOAD", "Loaded shop state from " + filename);
    }
    std::cout << "Loaded: " << filename << "\n";
}




