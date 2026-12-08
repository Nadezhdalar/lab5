#pragma once

#include "Command.h"
#include "Product.h"
#include <string>
#include <vector>

class AddProductCommand : public Command {
private:
    std::string type_;
    std::string name_;
    double price_;
    int quantity_;
    double weight_;

public:
    AddProductCommand(ShopFacade& facade,
                      const std::string& type,
                      const std::string& name,
                      double price,
                      int quantity,
                      double weight = -1.0);

    void execute() override;
    std::string getName() const override { return "AddProductCommand"; }
};


class ChangePriceCommand : public Command {
private:
    int productId_;
    Price newPrice_; 

public:
    ChangePriceCommand(ShopFacade& facade, int productId, const Price& newPrice);

    void execute() override;
    std::string getName() const override { return "ChangePriceCommand"; }
};


class ChangeQuantityCommand : public Command {
private:
    int productId_;
    int delta_;

public:
    ChangeQuantityCommand(ShopFacade& facade, int productId, int delta);

    void execute() override;
    std::string getName() const override { return "ChangeQuantityCommand"; }
};


class MoveProductCommand : public Command {
private:
    int productId_;
    int newWarehouseId_;

public:
    MoveProductCommand(ShopFacade& facade, int productId, int newWarehouseId);

    void execute() override;
    std::string getName() const override { return "MoveProductCommand"; }
};


class RemoveProductCommand : public Command {
private:
    int productId_;

public:
    RemoveProductCommand(ShopFacade& facade, int productId);

    void execute() override;
    std::string getName() const override { return "RemoveProductCommand"; }
};


class CreateOrderCommand : public Command {
private:
    std::string customer_;
    std::vector<int> items_;
    std::string deliveryType_;

public:
    CreateOrderCommand(ShopFacade& facade,
                       const std::string& customer,
                       const std::vector<int>& items,
                       const std::string& deliveryType);

    void execute() override;
    std::string getName() const override { return "CreateOrderCommand"; }
};


class CancelOrderCommand : public Command {
private:
    int orderId_;

public:
    CancelOrderCommand(ShopFacade& facade, int orderId);

    void execute() override;
    std::string getName() const override { return "CancelOrderCommand"; }
};


class ConfirmPaymentCommand : public Command {
private:
    int orderId_;

public:
    ConfirmPaymentCommand(ShopFacade& facade, int orderId);

    void execute() override;
    std::string getName() const override { return "ConfirmPaymentCommand"; }
};


class ShipOrderCommand : public Command {
private:
    int orderId_;

public:
    ShipOrderCommand(ShopFacade& facade, int orderId);

    void execute() override;
    std::string getName() const override { return "ShipOrderCommand"; }
};


class ShowStatisticsCommand : public Command {
public:
    explicit ShowStatisticsCommand(ShopFacade& facade);

    void execute() override;
    std::string getName() const override { return "ShowStatisticsCommand"; }
};


class ShowProductsCommand : public Command {
public:
    explicit ShowProductsCommand(ShopFacade& facade);

    void execute() override;
    std::string getName() const override { return "ShowProductsCommand"; }
};

class ShowOrdersCommand : public Command {
public:
    explicit ShowOrdersCommand(ShopFacade& facade);

    void execute() override;
    std::string getName() const override { return "ShowOrdersCommand"; }
};
