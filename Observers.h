#pragma once
#include <string>
#include <vector>
#include <memory>


enum class OrderStatus {
    Pending,
    Paid,
    Shipped,
    Delivered,
    Cancelled
};

inline std::string statusToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::Pending:   return "Pending";
        case OrderStatus::Paid:      return "Paid";
        case OrderStatus::Shipped:   return "Shipped";
        case OrderStatus::Delivered: return "Delivered";
        case OrderStatus::Cancelled: return "Cancelled";
        default:                     return "Unknown";
    }
}


class OrderEvent {
private:
    int orderId_;
    OrderStatus oldStatus_;
    OrderStatus newStatus_;
    std::string timestamp_;

public:
    OrderEvent(int orderId, OrderStatus oldStatus, OrderStatus newStatus, const std::string& timestamp = "")
        : orderId_(orderId), oldStatus_(oldStatus), newStatus_(newStatus), timestamp_(timestamp) {}

    int getOrderId() const { return orderId_; }
    OrderStatus getOldStatus() const { return oldStatus_; }
    OrderStatus getNewStatus() const { return newStatus_; }
    std::string getTimestamp() const { return timestamp_; }
    std::string toString() const;
};


class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onOrderEvent(const OrderEvent& event) = 0;
    virtual std::string getObserverName() const { return "Observer"; }
};


class IObservable {
public:
    virtual ~IObservable() = default;
    virtual void subscribe(IObserver* observer) = 0;
    virtual void unsubscribe(IObserver* observer) = 0;
    virtual void notify(const OrderEvent& event) = 0;
};


struct LogEntry {
    std::string category;
    std::string message;
};


