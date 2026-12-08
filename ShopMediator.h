#pragma once

#include <string>
#include <vector>

class Warehouse;
class OrderManager;
class PaymentSystem;
class DeliveryService;

class ShopMediator {
private:
    Warehouse& warehouse_;
    OrderManager& orderManager_;
    PaymentSystem& paymentSystem_;
    DeliveryService& deliveryService_;

public:
    ShopMediator(Warehouse& warehouse,
                 OrderManager& orderManager,
                 PaymentSystem& paymentSystem,
                 DeliveryService& deliveryService);

    ~ShopMediator() = default;

    ShopMediator(const ShopMediator&) = delete;
    ShopMediator& operator=(const ShopMediator&) = delete;

    void createOrder(const std::string& customer,
                     const std::vector<int>& productIds,
                     const std::string& deliveryType);
    void confirmPayment(int orderId);
    void shipOrder(int orderId);
    void cancelOrder(int orderId);
    void listOrders() const;
    void getStatistics() const;

    void onProductAdded(int productId);
    void onProductChanged(int productId);
    bool canRemoveProduct(int productId) const;
    bool canMoveProduct(int productId) const;
    bool canDecreaseQuantity(int productId, int delta) const;
    void onProductRemoved(int productId);
};
