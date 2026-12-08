#pragma once
#include "Product.h"
#include <memory>

class Order;


class Discount {
public:
    virtual ~Discount() = default;

    virtual void apply(Order& order) const = 0;
};

class PercentDiscount : public Discount {
private:
    double percent_; 

public:
    PercentDiscount(double percent = 10.0);
    void apply(Order& order) const override;
};

class FreeDeliveryDiscount : public Discount {
public:
    void apply(Order& order) const override;
};

class CashbackDiscount : public Discount {
private:
    double cashbackPercent_; 

public:
    CashbackDiscount(double cashbackPercent = 5.0);
    void apply(Order& order) const override;
};

class GiftDiscount : public Discount {
private:
    std::shared_ptr<Product> giftProduct_; 

public:
    GiftDiscount(std::shared_ptr<Product> giftProduct);
    void apply(Order& order) const override;
};
