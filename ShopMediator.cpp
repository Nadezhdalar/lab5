#include "ShopMediator.h"
#include "Warehouse.h"
#include "OrderManager.h"
#include "Deliveries.h"
#include "Observers.h"
#include "LoggingProxy.h"
#include <iostream>
#include <map>

ShopMediator::ShopMediator(Warehouse& warehouse,
                           OrderManager& orderManager,
                           PaymentSystem& paymentSystem,
                           DeliveryService& deliveryService)
    : warehouse_(warehouse),
      orderManager_(orderManager),
      paymentSystem_(paymentSystem),
      deliveryService_(deliveryService) {
}

void ShopMediator::createOrder(const std::string& customer,
                               const std::vector<int>& productIds,
                               const std::string& deliveryType) {
    if (productIds.empty()) {
        std::cout << "Список товаров заказа пуст.\n";
        return;
    }

    std::map<int, int> requestedQuantities;
    for (int id : productIds) {
        requestedQuantities[id]++;
    }

    for (const auto& pair : requestedQuantities) {
        int prodId = pair.first;
        int reqQty = pair.second;
        const Product* prod = warehouse_.findById(prodId);
        if (!prod) {
            std::cout << "Товар с ID " << prodId << " не найден на складе.\n";
            return;
        }
        if (!warehouse_.hasStock(prodId, reqQty)) {
            std::cout << "Недостаточно товара '" << prod->getName()
                      << "' на складе (доступно: " << prod->getQuantity()
                      << ", запрошено: " << reqQty << ").\n";
            return;
        }
    }

    auto delivery = deliveryService_.createDelivery(deliveryType);
    if (!delivery) {
        std::cout << "Неизвестный способ доставки: " << deliveryType
                  << ". Доступны: courier, pickup, post.\n";
        return;
    }

    std::vector<std::shared_ptr<Product>> orderItems;
    for (const auto& pair : requestedQuantities) {
        const Product* warehouseProd = warehouse_.findById(pair.first);
        auto cloned = warehouseProd->clone();
        int delta = pair.second - cloned->getQuantity();
        cloned->changeQuantity(delta);
        orderItems.push_back(std::shared_ptr<Product>(std::move(cloned)));
    }

    Order tempOrder(0, customer, orderItems, deliveryType);
    if (!delivery->isAvailable(tempOrder)) {
        std::cout << "Доставка '" << deliveryType
                  << "' недоступна для данного заказа.\n";
        return;
    }

    auto order = orderManager_.createOrder(customer, orderItems, deliveryType);
    if (!order) {
        return;
    }

    order->setDelivery(delivery);

    for (const auto& pair : requestedQuantities) {
        warehouse_.changeQuantity(pair.first, -pair.second);
    }

    LoggingProxy::log("MEDIATOR", "заказ #" + std::to_string(order->getId()) +
                      " оформлен для клиента '" + customer +
                      "', сумма с доставкой: " + std::to_string(order->getTotalPrice()) + " руб.");
    std::cout << "Заказ #" << order->getId() << " создан (статус: Pending). Итого: "
              << order->getTotalPrice() << " руб.\n";
}

void ShopMediator::confirmPayment(int orderId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) {
        std::cout << "Заказ #" << orderId << " не найден.\n";
        return;
    }
    if (order->getStatus() != OrderStatus::Pending) {
        std::cout << "Оплатить можно только заказ в статусе Pending.\n";
        return;
    }

    if (!paymentSystem_.processPayment(orderId, order->getTotalPrice())) {
        return;
    }

    if (!orderManager_.confirmPayment(orderId)) {
        paymentSystem_.refund(orderId);
        return;
    }

    std::cout << "Оплата заказа #" << orderId << " подтверждена.\n";
}

void ShopMediator::shipOrder(int orderId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) {
        std::cout << "Заказ #" << orderId << " не найден.\n";
        return;
    }
    if (order->getStatus() != OrderStatus::Paid) {
        std::cout << "Нельзя отправить заказ #" << orderId
                  << ", так как он ещё не оплачен (статус: "
                  << statusToString(order->getStatus()) << ").\n";
        return;
    }

    if (deliveryService_.scheduleDelivery(*order)) {
        orderManager_.shipOrder(orderId);
        std::cout << "Заказ #" << orderId << " передан в доставку (статус: Shipped).\n";
    }
}

void ShopMediator::cancelOrder(int orderId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) {
        std::cout << "Заказ #" << orderId << " не найден.\n";
        return;
    }

    bool wasPaid = (order->getStatus() == OrderStatus::Paid);

    if (!orderManager_.cancelOrder(orderId)) {
        return;
    }

    if (wasPaid) {
        paymentSystem_.refund(orderId);
    }

    for (const auto& item : order->getItems()) {
        if (item) {
            warehouse_.changeQuantity(item->getId(), item->getQuantity());
        }
    }

    LoggingProxy::log("MEDIATOR", "заказ #" + std::to_string(orderId) + " отменён, товары возвращены на склад");
    std::cout << "Заказ #" << orderId << " отменён. Товары возвращены на склад.\n";
}

void ShopMediator::listOrders() const {
    orderManager_.printAllOrders();
}

void ShopMediator::getStatistics() const {
    orderManager_.getStatistics(warehouse_.getTotalItemsCount());
    std::cout << "Баланс платёжной системы: " << paymentSystem_.checkBalance() << " руб.\n";
    std::cout << "Доступные способы доставки: ";
    auto methods = deliveryService_.getAvailableMethods();
    for (size_t i = 0; i < methods.size(); ++i) {
        std::cout << methods.at(i) << (i + 1 < methods.size() ? ", " : "\n");
    }
}

void ShopMediator::onProductAdded(int productId) {
    LoggingProxy::log("MEDIATOR", "на склад добавлен товар ID " + std::to_string(productId));
}

void ShopMediator::onProductChanged(int productId) {
    LoggingProxy::log("MEDIATOR", "обновлены параметры товара ID " + std::to_string(productId));
}

bool ShopMediator::canRemoveProduct(int productId) const {
    return true;
}

void ShopMediator::onProductRemoved(int productId) {
    LoggingProxy::log("MEDIATOR", "со склада удалён товар ID " + std::to_string(productId));
}

bool ShopMediator::canMoveProduct(int productId) const {
    return true;
}

bool ShopMediator::canDecreaseQuantity(int productId, int delta) const {
    return true;
}
