#include "Discounts.h"
#include "Order.h"
#include "Observers.h"
#include "LoggingProxy.h"
#include <iostream>
#include <string>

PercentDiscount::PercentDiscount(double percent)
    : percent_(percent) {}

void PercentDiscount::apply(Order& order) const {
    double currentPrice = order.getTotalPrice();
    double discountAmount = currentPrice * (percent_ / 100.0);
    order.setTotalPrice(currentPrice - discountAmount);
    LoggingProxy::log("DISCOUNT", "скидка " + std::to_string(static_cast<int>(percent_)) + "% на заказ #" + std::to_string(order.getId()));
}

void FreeDeliveryDiscount::apply(Order& order) const {
    order.setDeliveryCost(0.0);
    LoggingProxy::log("DISCOUNT", "Применена бесплатная доставка к заказу #" + std::to_string(order.getId()));
    std::cout << "Для заказа #" << order.getId() << " применена бесплатная доставка\n";
}

CashbackDiscount::CashbackDiscount(double cashbackPercent)
    : cashbackPercent_(cashbackPercent) {}

void CashbackDiscount::apply(Order& order) const {
    double cashbackAmount = order.getTotalPrice() * (cashbackPercent_ / 100.0);
    std::cout << "Клиенту " << order.getCustomer()
              << " начислено " << cashbackAmount << " бонусных баллов ("
              << cashbackPercent_ << "% от заказа #" << order.getId() << ")\n";
}

GiftDiscount::GiftDiscount(std::shared_ptr<Product> giftProduct)
    : giftProduct_(giftProduct) {}

void GiftDiscount::apply(Order& order) const {
    if (giftProduct_ != nullptr) {
        auto clonedGift = giftProduct_->clone();
        clonedGift->setPrice(Price(0));
        clonedGift->changeQuantity(1 - clonedGift->getQuantity());
        std::shared_ptr<Product> freeGift(std::move(clonedGift));
        order.addItem(freeGift);
        std::cout << "В заказ #" << order.getId() << " добавлен бесплатный товар\n";
    }
}
