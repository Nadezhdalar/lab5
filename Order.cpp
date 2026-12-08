#include "Order.h"
#include "Product.h"
#include "Deliveries.h"
#include "Discounts.h"
#include "Observers.h"
#include "LoggingProxy.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>

Order::Order(int id,
             const std::string& customer,
             const std::vector<std::shared_ptr<Product>>& items,
             const std::string& deliveryType)
    : id_(id),
      customer_(customer),
      items_(items),
      status_(OrderStatus::Pending),
      deliveryType_(deliveryType),
      delivery_(nullptr),
      paidAmount_(0.0),
      deliveryCost_(0.0) {
    totalPrice_ = 0.0;
    for (const auto& item : items_) {
        if (item != nullptr) {
            totalPrice_ += item->getTotalPrice();
        }
    }
}

int Order::getId() const { return id_; }
std::string Order::getCustomer() const { return customer_; }
OrderStatus Order::getStatus() const { return status_; }
std::string Order::getDeliveryType() const { return deliveryType_; }
double Order::getTotalPrice() const { return totalPrice_; }
double Order::getPaidAmount() const { return paidAmount_; }
double Order::getDeliveryCost() const { return deliveryCost_; }

double Order::getTotalWeight() const {
    double weight = 0.0;
    for (const auto& item : items_) {
        if (item != nullptr) {
            weight += item->getWeight() * item->getQuantity();
        }
    }
    return weight;
}

std::shared_ptr<Delivery> Order::getDelivery() const { return delivery_; }
const std::vector<std::shared_ptr<Product>>& Order::getItems() const { return items_; }

void Order::setStatus(OrderStatus newStatus) {
    if (status_ != newStatus) {
        OrderStatus oldStatus = status_;
        status_ = newStatus;

        if (newStatus == OrderStatus::Paid) {
            paidAmount_ = totalPrice_;
        }

        OrderEvent event(id_, oldStatus, newStatus, "");
        LoggingProxy::log("ORDER", "заказ #" + std::to_string(id_) + " статус: " + statusToString(oldStatus) + " -> " + statusToString(newStatus));
        notify(event);
    }
}

void Order::setTotalPrice(double price) {
    if (status_ == OrderStatus::Paid || status_ == OrderStatus::Shipped) {
        return;
    }
    totalPrice_ = (price < 0.0) ? 0.0 : price;
}

void Order::setDeliveryCost(double cost) {
    if (status_ == OrderStatus::Paid || status_ == OrderStatus::Shipped) {
        return;
    }
    totalPrice_ -= deliveryCost_;
    deliveryCost_ = (cost < 0.0) ? 0.0 : cost;
    totalPrice_ += deliveryCost_;
}

void Order::setDelivery(std::shared_ptr<Delivery> delivery) {
    delivery_ = delivery;
    if (delivery_ != nullptr) {
        setDeliveryCost(delivery_->getCost(*this));
    }
}

void Order::setDeliveryType(const std::string& type) {
    deliveryType_ = type;
}

void Order::addDiscount(std::shared_ptr<Discount> discount) {
    if (discount != nullptr && status_ == OrderStatus::Pending) {
        discounts_.push_back(discount);
        discount->apply(*this);
    }
}

void Order::applyDiscount(const Discount& discount) {
    if (status_ == OrderStatus::Pending) {
        discount.apply(*this);
    }
}

void Order::addItem(std::shared_ptr<Product> item) {
    if (item != nullptr && status_ == OrderStatus::Pending) {
        items_.push_back(item);
        totalPrice_ += item->getTotalPrice();
    }
}

void Order::addOrderLine(const Product& warehouseProduct, int orderedQuantity) {
    if (status_ != OrderStatus::Pending || orderedQuantity <= 0) {
        return;
    }
    std::unique_ptr<Product> cloned = warehouseProduct.clone();
    int delta = orderedQuantity - cloned->getQuantity();
    cloned->changeQuantity(delta);

    std::shared_ptr<Product> lineItem(std::move(cloned));
    items_.push_back(lineItem);
    totalPrice_ += lineItem->getTotalPrice();
}

void Order::removeItem(int productId) {
    if (status_ != OrderStatus::Pending) {
        return;
    }
    for (auto it = items_.begin(); it != items_.end(); ++it) {
        if (*it != nullptr && (*it)->getId() == productId) {
            totalPrice_ -= (*it)->getTotalPrice();
            if (totalPrice_ < 0.0) {
                totalPrice_ = 0.0;
            }
            items_.erase(it);
            break;
        }
    }
}

void Order::subscribe(IObserver* observer) {
    observers_.push_back(observer);
}

void Order::unsubscribe(IObserver* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
}

void Order::notify(const OrderEvent& event) {
    for (IObserver* observer : observers_) {
        if (observer != nullptr) {
            observer->onOrderEvent(event);
        }
    }
}

Order& operator+(Order& order, const Discount& discount) {
    discount.apply(order);
    return order;
}

Order& operator<<(Delivery& delivery, Order& order) {
    std::shared_ptr<Delivery> deliveryPtr(&delivery, [](Delivery*) {});
    order.setDelivery(deliveryPtr);
    return order;
}

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << "Order[#" << order.getId()
       << ", customer=" << order.getCustomer()
       << ", delivery=" << order.getDeliveryType()
       << ", status=" << statusToString(order.getStatus())
       << ", items=" << order.getItems().size()
       << ", total=" << order.getTotalPrice() << "]";
    if (order.getPaidAmount() > 0.0) {
        os << " (paid=" << order.getPaidAmount() << ")";
    }
    return os;
}

Order Order::parse(const std::string& line) {
    std::istringstream iss(line);
    std::string idStr, customer, deliveryType;

    if (!std::getline(iss, idStr, ';') ||
        !std::getline(iss, customer, ';') ||
        !std::getline(iss, deliveryType)) {
        throw std::invalid_argument("Ошибка разбора Order: неверный формат строки");
    }

    int id = std::stoi(idStr);
    if (customer.empty()) {
        throw std::invalid_argument("Имя клиента в заказе не может быть пустым");
    }
    return Order(id, customer, {}, deliveryType);
}

bool operator==(const Order& left, const Order& right) {
    return left.getId() == right.getId();
}
