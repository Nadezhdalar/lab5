#include "Deliveries.h"
#include "Order.h"
#include "Observers.h"
#include "LoggingProxy.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype>

CourierDelivery::CourierDelivery(double baseCost, double freeThreshold)
    : baseCost_(baseCost), freeThreshold_(freeThreshold) {}

double CourierDelivery::getCost(const Order& order) const {
    if (order.getTotalPrice() >= freeThreshold_) {
        return 0.0;
    }
    return baseCost_;
}

std::string CourierDelivery::getEstimatedTime() const {
    return "1-2 дня";
}

bool CourierDelivery::isAvailable(const Order& order) const {
    return order.getTotalWeight() <= 30.0;
}

PickupDelivery::PickupDelivery(const std::string& pickupPoint)
    : pickupPoint_(pickupPoint) {}

double PickupDelivery::getCost(const Order& order) const {
    return 0.0;
}

std::string PickupDelivery::getEstimatedTime() const {
    return "Сегодня (" + pickupPoint_ + ")";
}

bool PickupDelivery::isAvailable(const Order& order) const {
    return true;
}

PostDelivery::PostDelivery(double costPerKg)
    : costPerKg_(costPerKg) {}

double PostDelivery::getCost(const Order& order) const {
    return order.getTotalWeight() * costPerKg_;
}

std::string PostDelivery::getEstimatedTime() const {
    return "5-10 дней";
}

bool PostDelivery::isAvailable(const Order& order) const {
    return order.getTotalWeight() <= 10.0;
}

DeliveryProxy::DeliveryProxy(std::shared_ptr<Delivery> realDelivery)
    : realDelivery_(realDelivery),
      cachedCost_(0.0),
      hasCache_(false),
      cachedOrderId_(-1),
      cachedWeight_(0.0),
      cachedTotalPrice_(0.0),
      cachedItemsCount_(0) {}

void DeliveryProxy::invalidateCache() const {
    hasCache_ = false;
    cachedOrderId_ = -1;
}

double DeliveryProxy::getCost(const Order& order) const {
    if (!isAvailable(order)) {
        LoggingProxy::log("DELIVERY_PROXY", "Доставка недоступна для заказа #" + std::to_string(order.getId()));
        throw std::runtime_error("Доставка недоступна");
    }

    if (hasCache_ && cachedOrderId_ == order.getId()) {
        LoggingProxy::log("DELIVERY_PROXY", "Взято из кэша для заказа #" + std::to_string(order.getId()));
        return cachedCost_;
    }

    LoggingProxy::log("DELIVERY_PROXY", "Расчёт доставки для заказа #" + std::to_string(order.getId()));
    cachedCost_ = realDelivery_->getCost(order);
    cachedOrderId_ = order.getId();
    hasCache_ = true;

    return cachedCost_;
}

std::string DeliveryProxy::getEstimatedTime() const {
    return realDelivery_->getEstimatedTime();
}

bool DeliveryProxy::isAvailable(const Order& order) const {
    if (order.getItems().empty()) {
        std::cout << "Заказ пуст\n";
        return false;
    }

    if (!realDelivery_->isAvailable(order)) {
        std::cout << "Превышен допустимый вес (" << order.getTotalWeight() << " кг)\n";
        return false;
    }

    return true;
}

DeliveryProxy& operator<<(DeliveryProxy& proxy, Order& order) {
    if (proxy.isAvailable(order)) {
        double cost = proxy.getCost(order);
        order.setDeliveryCost(cost);
        std::cout << "Доставка: " << cost << " руб., срок: " << proxy.getEstimatedTime() << "\n";
    } else {
        std::cout << "Доставка недоступна\n";
    }
    return proxy;
}

std::shared_ptr<Delivery> DeliveryService::createDelivery(const std::string& type) const {
    std::string lowerType = type;
    for (size_t i = 0; i < lowerType.size(); ++i) {
        lowerType[i] = tolower(lowerType[i]);
    }

    std::shared_ptr<Delivery> baseDelivery;
    if (lowerType == "courier") {
        baseDelivery = std::make_shared<CourierDelivery>();
    } else if (lowerType == "pickup") {
        baseDelivery = std::make_shared<PickupDelivery>();
    } else if (lowerType == "post") {
        baseDelivery = std::make_shared<PostDelivery>();
    } else {
        return nullptr;
    }

    return std::make_shared<DeliveryProxy>(baseDelivery);
}

bool DeliveryService::scheduleDelivery(Order& order) {
    auto delivery = order.getDelivery();
    if (!delivery) {
        delivery = createDelivery(order.getDeliveryType());
        if (!delivery) {
            std::cout << "Неизвестный тип доставки: " << order.getDeliveryType() << "\n";
            return false;
        }
        order.setDelivery(delivery);
    }

    if (!delivery->isAvailable(order)) {
        std::cout << "Доставка '" << order.getDeliveryType() << "' недоступна для заказа #" << order.getId() << "\n";
        return false;
    }

    double cost = delivery->getCost(order);
    order.setDeliveryCost(cost);
    LoggingProxy::log("DELIVERY", "заказ #" + std::to_string(order.getId()) + " передан в доставку");
    std::cout << "Заказ #" << order.getId() << " передан в доставку (" << delivery->getEstimatedTime() << ")\n";
    return true;
}

std::vector<std::string> DeliveryService::getAvailableMethods() const {
    return { "courier", "pickup", "post" };
}
