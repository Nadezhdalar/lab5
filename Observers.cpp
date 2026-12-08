#include "Observers.h"
#include <iostream>
#include <sstream>

std::string OrderEvent::toString() const {
    std::ostringstream oss;
    oss << "Заказ #" << orderId_ << ": "
        << statusToString(oldStatus_) << " -> " << statusToString(newStatus_);
    if (!timestamp_.empty()) {
        oss << " (" << timestamp_ << ")";
    }
    return oss.str();
}
