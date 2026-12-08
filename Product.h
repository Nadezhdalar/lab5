#pragma once
#include <stdexcept>
#include <string>
#include <memory>
#include <iostream>


class Price {
private:
    int value_; 
public:
    Price(int val) {
        if (val < 0) throw std::invalid_argument("Цена не может быть отрицательной");
        value_ = val;
    }
    int getValue() const { return value_; }
    void setValue(int newVal) {
        if (newVal < 0) throw std::invalid_argument("Цена не может быть отрицательной");
        value_ = newVal;
    }
};

class Quantity {
private:
    int value_;
public:
    Quantity(int val) {
        if (val < 0) throw std::invalid_argument("Количество не может быть отрицательным");
        value_ = val;
    }
    int getValue() const { return value_; }
    void setValue(int newVal) {
        if (newVal < 0) throw std::invalid_argument("Количество не может быть отрицательным");
        value_ = newVal;
    }

    void change(int delta) {
        if (value_ + delta < 0) {
            throw std::invalid_argument("Количество после изменения не может быть отрицательным");
        }
        value_ += delta;
    }
};

class Weight {
private:
    double value_;
public:
    Weight(double val) {
        if (val < 0.0) throw std::invalid_argument("Вес не может быть отрицательным");
        value_ = val;
    }
    double getValue() const { return value_; }
    void setValue(double newVal) {
        if (newVal < 0.0) throw std::invalid_argument("Вес не может быть отрицательным");
        value_ = newVal;
    }
};


class Warehouse;

class Product {
protected:
    int id;
    std::string name;
    Price price_;
    Quantity quantity_;
    Weight weight_;
    std::string category;
    int warehouseId_ = 1; 

public:
    Product(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight, const std::string& category);
    Product(const Product& other);
    Product& operator=(const Product& other);
    Product(Product&& other) noexcept;
    Product& operator=(Product&& other) noexcept;
    virtual ~Product() = default;

    int getId() const { return id; }
    std::string getName() const { return name; }
    int getPrice() const { return price_.getValue(); }
    int getQuantity() const { return quantity_.getValue(); }
    double getWeight() const { return weight_.getValue(); }
    std::string getCategory() const { return category; }
    int getWarehouseId() const { return warehouseId_; }
    double getTotalPrice() const { return static_cast<double>(price_.getValue()) * quantity_.getValue(); }


    void setPrice(const Price& p) { price_ = p; }
    void changePrice(double newPrice);
    void changeQuantity(int delta);
    void setWarehouseId(int newWarehouseId) { warehouseId_ = newWarehouseId; }

    void transferTo(Warehouse& targetWarehouse, int amount);
    virtual std::unique_ptr<Product> clone() const = 0;
    virtual void print() const;
    virtual std::string getExtraInfo() const { return ""; }
        
    static std::unique_ptr<Product> parse(const std::string& line);

};


class Electronics : public Product {
public:
    Electronics(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Product(id, name, p, q, w, "electronics") {}
};

class Clothing : public Product {
public:
    Clothing(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Product(id, name, p, q, w, "clothing") {}
};

class Food : public Product {
public:
    Food(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Product(id, name, p, q, w, "food") {}
};



class Smartphone : public Electronics {
public:
    Smartphone(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Electronics(id, name, p, q, w) {}

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Smartphone>(*this);
    }
};

class Laptop : public Electronics {
public:
    Laptop(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Electronics(id, name, p, q, w) {}

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Laptop>(*this);
    }
};

class TShirt : public Clothing {
public:
    TShirt(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Clothing(id, name, p, q, w) {}

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<TShirt>(*this);
    }
};

class Jacket : public Clothing {
public:
    Jacket(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Clothing(id, name, p, q, w) {}

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Jacket>(*this);
    }
};

class Milk : public Food {
public:
    Milk(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Food(id, name, p, q, w) {}

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Milk>(*this);
    }
};

class Bread : public Food {
public:
    Bread(int id, const std::string& name, const Price& p, const Quantity& q, const Weight& w)
        : Food(id, name, p, q, w) {}

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Bread>(*this);
    }
};

std::ostream& operator<<(std::ostream& os, const Product& product);
