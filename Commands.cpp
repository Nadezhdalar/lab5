#include "Commands.h"
#include "ShopFacade.h"
#include <iostream>

void CommandHistory::push(std::unique_ptr<Command> command) {
    if (command) {
        history_.push_back(std::move(command));
    }
}

const Command* CommandHistory::getLastCommand() const {
    if (history_.empty()) {
        return nullptr;
    }
    return history_.back().get();
}

size_t CommandHistory::size() const {
    return history_.size();
}

void CommandHistory::printHistory() const {
    if (history_.empty()) {
        std::cout << "История команд пуста.\n";
        return;
    }
    std::cout << "История выполненных команд:\n";
    for (size_t i = 0; i < history_.size(); ++i) {
        std::cout << (i + 1) << ". " << history_[i]->getName() << "\n";
    }
}

AddProductCommand::AddProductCommand(ShopFacade& facade,
                                     const std::string& type,
                                     const std::string& name,
                                     double price,
                                     int quantity,
                                     double weight)
    : Command(facade),
      type_(type),
      name_(name),
      price_(price),
      quantity_(quantity),
      weight_(weight) {}

void AddProductCommand::execute() {
    facade_.addProduct(type_, name_, price_, quantity_, weight_);
}

ChangePriceCommand::ChangePriceCommand(ShopFacade& facade, int productId, const Price& newPrice)
    : Command(facade), productId_(productId), newPrice_(newPrice) {}

void ChangePriceCommand::execute() {
    facade_.changePrice(productId_, static_cast<double>(newPrice_.getValue()));
}

ChangeQuantityCommand::ChangeQuantityCommand(ShopFacade& facade, int productId, int delta)
    : Command(facade), productId_(productId), delta_(delta) {}

void ChangeQuantityCommand::execute() {
    facade_.changeQuantity(productId_, delta_);
}

MoveProductCommand::MoveProductCommand(ShopFacade& facade, int productId, int newWarehouseId)
    : Command(facade), productId_(productId), newWarehouseId_(newWarehouseId) {}

void MoveProductCommand::execute() {
    facade_.moveProduct(productId_, newWarehouseId_);
}

RemoveProductCommand::RemoveProductCommand(ShopFacade& facade, int productId)
    : Command(facade), productId_(productId) {}

void RemoveProductCommand::execute() {
    facade_.removeProduct(productId_);
}

CreateOrderCommand::CreateOrderCommand(ShopFacade& facade,
                                       const std::string& customer,
                                       const std::vector<int>& items,
                                       const std::string& deliveryType)
    : Command(facade),
      customer_(customer),
      items_(items),
      deliveryType_(deliveryType) {}

void CreateOrderCommand::execute() {
    facade_.createOrder(customer_, items_, deliveryType_);
}

CancelOrderCommand::CancelOrderCommand(ShopFacade& facade, int orderId)
    : Command(facade), orderId_(orderId) {}

void CancelOrderCommand::execute() {
    facade_.cancelOrder(orderId_);
}

ConfirmPaymentCommand::ConfirmPaymentCommand(ShopFacade& facade, int orderId)
    : Command(facade), orderId_(orderId) {}

void ConfirmPaymentCommand::execute() {
    facade_.confirmPayment(orderId_);
}

ShipOrderCommand::ShipOrderCommand(ShopFacade& facade, int orderId)
    : Command(facade), orderId_(orderId) {}

void ShipOrderCommand::execute() {
    facade_.shipOrder(orderId_);
}

ShowStatisticsCommand::ShowStatisticsCommand(ShopFacade& facade)
    : Command(facade) {}

void ShowStatisticsCommand::execute() {
    facade_.getStatistics();
}

ShowProductsCommand::ShowProductsCommand(ShopFacade& facade)
    : Command(facade) {}

void ShowProductsCommand::execute() {
    facade_.listProducts();
}

ShowOrdersCommand::ShowOrdersCommand(ShopFacade& facade)
    : Command(facade) {}

void ShowOrdersCommand::execute() {
    facade_.listOrders();
}
