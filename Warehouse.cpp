#include "Warehouse.h"
#include "Observers.h"
#include "LogEvent.h"
#include "LoggingProxy.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <sstream>

void Warehouse::addProduct(std::unique_ptr<Product> product) {
    if (!product) {
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", "Попытка добавить пустой товар на склад"));
        throw std::invalid_argument("Нельзя добавить пустой товар");
    }
    if (findById(product->getId()) != nullptr) {
        std::string errMsg = "Товар с ID " + std::to_string(product->getId()) + " уже существует на складе";
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", errMsg));
        throw std::invalid_argument(errMsg);
    }

    int id = product->getId();
    std::string name = product->getName();
    int qty = product->getQuantity();
    int whId = product->getWarehouseId();

    products_.push_back(std::move(product));

    std::string msg = "Product " + name + " (ID=" + std::to_string(id) + ") added to warehouse #" +
                      std::to_string(whId) + ", stock=" + std::to_string(qty);
    if (logger_) {
        logger_->log(LogEvent("INFO", "WAREHOUSE", msg));
    } else {
        LoggingProxy::log("WAREHOUSE", msg);
    }
}

void Warehouse::printAll() const {
    std::cout << "Содержимое склада:\n";
    if (products_.empty()) {
        std::cout << "Склад пуст.\n";
    } else {
        for (const auto& p : products_) {
            p->print();
        }
    }
}

Warehouse Warehouse::clone() const {
    Warehouse copy;
    for (const auto& p : products_) {
        copy.addProduct(p->clone());
    }
    return copy;
}

Product* Warehouse::findById(int id) {
    for (auto& p : products_) {
        if (p->getId() == id) {
            return p.get();
        }
    }
    return nullptr;
}

const Product* Warehouse::findById(int id) const {
    for (const auto& p : products_) {
        if (p->getId() == id) {
            return p.get();
        }
    }
    return nullptr;
}

bool Warehouse::removeProduct(int id) {
    auto it = std::find_if(products_.begin(), products_.end(),
        [id](const std::unique_ptr<Product>& p) { return p->getId() == id; });
    if (it == products_.end()) {
        if (logger_) {
            logger_->log(LogEvent("ERROR", "ERROR", "Не удалось удалить товар: ID " + std::to_string(id) + " не найден"));
        }
        return false;
    }

    std::string name = (*it)->getName();
    products_.erase(it);

    std::string msg = "Product " + name + " (ID=" + std::to_string(id) + ") removed from warehouse";
    if (logger_) {
        logger_->log(LogEvent("INFO", "WAREHOUSE", msg));
    } else {
        LoggingProxy::log("WAREHOUSE", msg);
    }
    return true;
}

bool Warehouse::changePrice(int id, double newPrice) {
    if (newPrice < 0.0) {
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", "Цена не может быть отрицательной"));
        throw std::invalid_argument("Цена не может быть отрицательной");
    }
    Product* p = findById(id);
    if (!p) {
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", "Товар ID " + std::to_string(id) + " не найден для смены цены"));
        return false;
    }

    int oldPrice = p->getPrice();
    p->changePrice(newPrice);

    std::string msg = p->getName() + " (ID=" + std::to_string(id) + "): " +
                      std::to_string(oldPrice) + " -> " + std::to_string(static_cast<int>(newPrice));
    if (logger_) {
        logger_->log(LogEvent("INFO", "PRICE", msg));
    } else {
        LoggingProxy::log("PRICE", msg);
    }
    return true;
}

bool Warehouse::changeQuantity(int id, int delta) {
    Product* p = findById(id);
    if (!p) {
        return false;
    }
    if (p->getQuantity() + delta < 0) {
        if (logger_) {
            logger_->log(LogEvent("ERROR", "ERROR", "insufficient stock of " + p->getName() +
                         " (requested " + std::to_string(-delta) + ", available " + std::to_string(p->getQuantity()) + ")"));
        }
        return false;
    }
    p->changeQuantity(delta);

    std::string msg = "Quantity of " + p->getName() + " (ID=" + std::to_string(id) +
                      ") changed by " + std::to_string(delta) + ", stock=" + std::to_string(p->getQuantity());
    if (logger_) {
        logger_->log(LogEvent("INFO", "WAREHOUSE", msg));
    } else {
        LoggingProxy::log("WAREHOUSE", msg);
    }
    return true;
}

bool Warehouse::moveProduct(int id, int newWarehouseId) {
    if (newWarehouseId <= 0) {
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", "Номер склада должен быть положительным"));
        throw std::invalid_argument("Номер склада должен быть положительным");
    }
    Product* p = findById(id);
    if (!p) {
        if (logger_) logger_->log(LogEvent("ERROR", "ERROR", "Товар ID " + std::to_string(id) + " не найден для перемещения"));
        return false;
    }

    int oldWarehouseId = p->getWarehouseId();
    p->setWarehouseId(newWarehouseId);

    std::string msg = "Product " + p->getName() + " (ID=" + std::to_string(id) + ") moved from warehouse #" +
                      std::to_string(oldWarehouseId) + " to warehouse #" + std::to_string(newWarehouseId);
    if (logger_) {
        logger_->log(LogEvent("INFO", "WAREHOUSE", msg));
    } else {
        LoggingProxy::log("WAREHOUSE", msg);
    }
    return true;
}

bool Warehouse::hasStock(int id, int requiredQuantity) const {
    if (requiredQuantity <= 0) {
        return false;
    }
    const Product* p = findById(id);
    return p != nullptr && p->getQuantity() >= requiredQuantity;
}

int Warehouse::getTotalItemsCount() const {
    int total = 0;
    for (const auto& p : products_) {
        total += p->getQuantity();
    }
    return total;
}

std::ostream& operator<<(std::ostream& os, const Warehouse& warehouse) {
    os << "Warehouse[positions=" << warehouse.size()
       << ", totalItems=" << warehouse.getTotalItemsCount() << "]: ";
    bool first = true;
    for (const auto& product : warehouse) {
        if (!first) {
            os << ", ";
        }
        os << product.getName() << "=" << product.getQuantity();
        first = false;
    }
    if (first) {
        os << "empty";
    }
    return os;
}

Warehouse Warehouse::parse(const std::string& data) {
    Warehouse result;
    std::istringstream stream(data);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty()) {
            result.addProduct(Product::parse(line));
        }
    }
    return result;
}
