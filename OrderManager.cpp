#include "OrderManager.h"
#include "Observers.h"
#include "LogEvent.h"
#include "LoggingProxy.h"
#include <iostream>
#include <algorithm>
#include <sstream>

bool PaymentSystem::processPayment(int orderId, double amount) {
    if (amount < 0.0) {
        std::cout << "Неверная сумма оплаты\n";
        return false;
    }
    if (paidOrders_.count(orderId) > 0) {
        std::cout << "Заказ #" << orderId << " уже оплачен\n";
        return false;
    }

    paidOrders_[orderId] = amount;
    shopBalance_ += amount;

    LoggingProxy::log("PAYMENT", "оплата заказа #" + std::to_string(orderId) + " (" + std::to_string(amount) + " руб.)");
    return true;
}

bool PaymentSystem::refund(int orderId) {
    auto it = paidOrders_.find(orderId);
    if (it == paidOrders_.end()) {
        return false;
    }

    double amount = it->second;
    shopBalance_ -= amount;
    if (shopBalance_ < 0.0) {
        shopBalance_ = 0.0;
    }
    paidOrders_.erase(it);

    LoggingProxy::log("PAYMENT", "возврат по заказу #" + std::to_string(orderId) + " (" + std::to_string(amount) + " руб.)");
    return true;
}

double PaymentSystem::checkBalance() const {
    return shopBalance_;
}

OrderManager::OrderManager(int maxActiveOrders, std::shared_ptr<ILogger> logger)
    : turnover_(0.0),
      maxActiveOrders_(maxActiveOrders),
      activeOrdersCount_(0),
      paidOrdersCount_(0),
      nextOrderId_(1),
      logger_(std::move(logger)) {}

std::shared_ptr<Order> OrderManager::createOrder(const std::string& customer,
                                                 const std::vector<std::shared_ptr<Product>>& items,
                                                 const std::string& deliveryType) {
    if (activeOrdersCount_ >= maxActiveOrders_) {
        std::string errMsg = "Превышен лимит активных заказов (" + std::to_string(maxActiveOrders_) + ")";
        std::cout << errMsg << "\n";
        if (logger_) {
            logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        } else {
            LoggingProxy::log("ERROR", errMsg);
        }
        return nullptr;
    }

    auto newOrder = std::make_shared<Order>(nextOrderId_++, customer, items, deliveryType);
    newOrder->subscribe(this);

    orders_.push_back(newOrder);
    activeOrdersCount_++;

    if (std::find(customers_.begin(), customers_.end(), customer) == customers_.end()) {
        customers_.push_back(customer);
    }

    std::ostringstream oss;
    oss << "Order #" << newOrder->getId() << " created for " << customer << ", status PENDING";

    if (logger_) {
        logger_->log(LogEvent("INFO", "ORDER", oss.str()));
    } else {
        LoggingProxy::log("ORDER", oss.str());
    }
    return newOrder;
}

bool OrderManager::confirmPayment(int orderId) {
    auto order = findOrderById(orderId);
    if (!order) {
        std::string errMsg = "Заказ #" + std::to_string(orderId) + " не найден";
        std::cout << errMsg << "\n";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        return false;
    }
    if (order->getStatus() != OrderStatus::Pending) {
        std::string errMsg = "Оплатить можно только заказ в статусе Pending";
        std::cout << errMsg << "\n";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        return false;
    }
    updateStatus(order, OrderStatus::Paid);
    return true;
}

bool OrderManager::shipOrder(int orderId) {
    auto order = findOrderById(orderId);
    if (!order) {
        std::string errMsg = "Order #" + std::to_string(orderId) + " cannot be shipped: order not found";
        std::cout << errMsg << "\n";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        return false;
    }
    if (order->getStatus() != OrderStatus::Paid) {
        std::string errMsg = "Order #" + std::to_string(orderId) + " cannot be shipped: payment not confirmed";
        std::cout << errMsg << "\n";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        return false;
    }
    updateStatus(order, OrderStatus::Shipped);
    return true;
}

bool OrderManager::cancelOrder(int orderId) {
    auto order = findOrderById(orderId);
    if (!order) {
        std::string errMsg = "Заказ #" + std::to_string(orderId) + " не найден";
        std::cout << errMsg << "\n";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        return false;
    }
    if (order->getStatus() == OrderStatus::Shipped || order->getStatus() == OrderStatus::Delivered) {
        std::string errMsg = "Нельзя отменить отправленный заказ #" + std::to_string(orderId);
        std::cout << errMsg << "\n";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        return false;
    }
    if (order->getStatus() == OrderStatus::Cancelled) {
        std::string errMsg = "Заказ #" + std::to_string(orderId) + " уже отменён";
        std::cout << errMsg << "\n";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        return false;
    }

    if (order->getStatus() == OrderStatus::Paid) {
        turnover_ -= order->getPaidAmount();
        if (turnover_ < 0.0) turnover_ = 0.0;
        if (paidOrdersCount_ > 0) paidOrdersCount_--;
    }

    order->setStatus(OrderStatus::Cancelled);

    std::string msg = "order #" + std::to_string(orderId) + ": cancelled by user";
    if (logger_) {
        logger_->log(LogEvent("INFO", "ORDER", msg));
    } else {
        LoggingProxy::log("ORDER", msg);
    }
    return true;
}

std::shared_ptr<Order> OrderManager::findOrderById(int orderId) const {
    for (const auto& order : orders_) {
        if (order != nullptr && order->getId() == orderId) {
            return order;
        }
    }
    return nullptr;
}

bool OrderManager::hasActiveOrderWithProduct(int productId) const {
    for (const auto& order : orders_) {
        if (!order) continue;
        OrderStatus st = order->getStatus();
        if (st == OrderStatus::Pending || st == OrderStatus::Paid) {
            for (const auto& item : order->getItems()) {
                if (item && item->getId() == productId) {
                    return true;
                }
            }
        }
    }
    return false;
}

void OrderManager::printAllOrders() const {
    if (orders_.empty()) {
        std::cout << "Заказов нет\n";
        return;
    }
    std::cout << "Заказы:\n";
    for (const auto& order : orders_) {
        if (order != nullptr) {
            std::cout << *order << "\n";
        }
    }
}

void OrderManager::getStatistics(int warehouseLoad) const {
    std::cout << "Статистика:\n"
              << "Всего заказов: " << orders_.size() << " (активных: " << activeOrdersCount_ << "/" << maxActiveOrders_ << ")\n"
              << "Оплачено: " << paidOrdersCount_ << "\n"
              << "Оборот: " << turnover_ << " руб.\n"
              << "Клиентов: " << customers_.size() << "\n"
              << "Товаров на складе: " << warehouseLoad << "\n";
}

void OrderManager::onOrderEvent(const OrderEvent& event) {
    if (event.getNewStatus() == OrderStatus::Paid) {
        for (const auto& order : orders_) {
            if (order != nullptr && order->getId() == event.getOrderId()) {
                turnover_ += order->getTotalPrice();
                paidOrdersCount_++;
                std::cout << "Заказ #" << event.getOrderId() << " оплачен, оборот: " << turnover_ << " руб.\n";
                break;
            }
        }
    }
    else if (event.getNewStatus() == OrderStatus::Cancelled || event.getNewStatus() == OrderStatus::Delivered) {
        if (activeOrdersCount_ > 0) {
            activeOrdersCount_--;
        }
        std::cout << "Заказ #" << event.getOrderId() << " закрыт, активных: " << activeOrdersCount_ << "\n";
    }
}

void OrderManager::updateStatus(std::shared_ptr<Order> order, OrderStatus newStatus) {
    if (order != nullptr) {
        order->setStatus(newStatus);
        std::string msg = "order #" + std::to_string(order->getId()) + ": status changed to " + statusToString(newStatus);
        if (logger_) {
            logger_->log(LogEvent("INFO", "ORDER", msg));
        } else {
            LoggingProxy::log("ORDER", msg);
        }
    }
}

double OrderManager::getTurnover() const { return turnover_; }
int OrderManager::getCustomerCount() const { return static_cast<int>(customers_.size()); }
int OrderManager::getActiveOrdersCount() const { return activeOrdersCount_; }

void OrderManager::replaceAllOrders(const std::vector<std::shared_ptr<Order>>& newOrders) {
    orders_.clear();
    customers_.clear();
    turnover_ = 0.0;
    activeOrdersCount_ = 0;
    paidOrdersCount_ = 0;
    int maxId = 0;

    for (const auto& order : newOrders) {
        if (!order) continue;
        orders_.push_back(order);

        if (order->getId() > maxId) {
            maxId = order->getId();
        }

        bool customerExists = false;
        for (const auto& c : customers_) {
            if (c == order->getCustomer()) {
                customerExists = true;
                break;
            }
        }
        if (!customerExists) {
            customers_.push_back(order->getCustomer());
        }

        OrderStatus st = order->getStatus();
        if (st == OrderStatus::Pending || st == OrderStatus::Paid || st == OrderStatus::Shipped) {
            activeOrdersCount_++;
        }
        if (st == OrderStatus::Paid || st == OrderStatus::Shipped || st == OrderStatus::Delivered) {
            paidOrdersCount_++;
            turnover_ += order->getTotalPrice();
        }
    }

    nextOrderId_ = maxId + 1;
}
