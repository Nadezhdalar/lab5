#pragma once
#include <vector>
#include <memory>
#include "Product.h"
#include "ILogger.h"

class Warehouse {
private:
    std::vector<std::unique_ptr<Product>> products_;
    std::shared_ptr<ILogger> logger_;

public:
    Warehouse(std::shared_ptr<ILogger> logger = nullptr) : logger_(std::move(logger)) {}
    Warehouse(const Warehouse&) = delete;
    Warehouse& operator=(const Warehouse&) = delete;
    Warehouse(Warehouse&&) = default;
    Warehouse& operator=(Warehouse&&) = default;

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }

    
    void addProduct(std::unique_ptr<Product> product);
    void printAll() const;
    Warehouse clone() const;

    
    Product* findById(int id);
    const Product* findById(int id) const;
    bool removeProduct(int id);
    bool changePrice(int id, double newPrice);
    bool changeQuantity(int id, int delta);
    bool moveProduct(int id, int newWarehouseId);
    bool hasStock(int id, int requiredQuantity) const;
    int getTotalItemsCount() const;
    size_t size() const { return products_.size(); }
    void clear() { products_.clear(); }

    
    static Warehouse parse(const std::string& data);


    class Iterator {
    private:
        std::vector<std::unique_ptr<Product>>::const_iterator current_;
    public:
        Iterator(std::vector<std::unique_ptr<Product>>::const_iterator it) : current_(it) {}
        Product& operator*() const { return **current_; }
        Product* operator->() const { return current_->get(); }
        Iterator& operator++() { ++current_; return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
    };

    Iterator begin() const { return Iterator(products_.begin()); }
    Iterator end() const { return Iterator(products_.end()); }
};


std::ostream& operator<<(std::ostream& os, const Warehouse& warehouse);
