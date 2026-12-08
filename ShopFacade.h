#pragma once

#include "ILogger.h"
#include "LoggingProxy.h"
#include <string>
#include <vector>
#include <memory>

class Warehouse;
class ShopMediator;
class Command;
class CommandHistory;
class Handler;
class ShopSystem;

class ShopFacade {
private:
    Warehouse& warehouse_;
    ShopMediator& mediator_;
    std::shared_ptr<ILogger> logger_;
    std::unique_ptr<CommandHistory> history_;
    std::unique_ptr<Handler> chainHead_;
    ShopSystem* shopSystem_ = nullptr;

public:

    ShopFacade(Warehouse& warehouse, ShopMediator& mediator, std::shared_ptr<ILogger> logger = nullptr);
    ~ShopFacade();

    ShopFacade(const ShopFacade&) = delete;
    ShopFacade& operator=(const ShopFacade&) = delete;

    std::shared_ptr<ILogger> getLogger() const { return logger_; }
    void setLoggerMode(const std::string& type, const std::string& filename = "shop.log");
    void setLogFormat(const std::string& format);


    void addProduct(const std::string& type, const std::string& name, double price, int quantity, double weight = -1.0);
    void changePrice(int productId, double newPrice);
    void changePrice(const std::string& productName, double newPrice);
    void changeQuantity(int productId, int delta);
    void moveProduct(int productId, int newWarehouseId);
    void removeProduct(int productId);
    void listProducts() const;

  
    void createOrder(const std::string& customer, const std::vector<int>& productIds, const std::string& deliveryType);
    void cancelOrder(int orderId);
    void confirmPayment(int orderId);
    void shipOrder(int orderId);
    void listOrders() const;
    void getStatistics() const;


    void executeCommand(std::unique_ptr<Command> cmd);
    void processInput(const std::string& input);

    void setShopSystem(ShopSystem* system) { shopSystem_ = system; }
    ShopSystem* getShopSystem() const { return shopSystem_; }
    void saveShop(const std::string& filename);
    void loadShop(const std::string& filename);

};
