#include "Product.h"
#include "Warehouse.h"
#include <stdexcept>
#include <sstream>

Product::Product(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight, const std::string& category)
    : id(id), name(name), price_(price), quantity_(quantity), weight_(weight), category(category), warehouseId_(1) {
    if (name.empty()) {
        throw std::invalid_argument("Название не может быть пустым");
    }
}

Product::Product(const Product& other)
    : id(other.id), name(other.name), price_(other.price_), quantity_(other.quantity_),
      weight_(other.weight_), category(other.category), warehouseId_(other.warehouseId_) {}

Product& Product::operator=(const Product& other) {
    if (this != &other) {
        id = other.id;
        name = other.name;
        price_ = other.price_;
        quantity_ = other.quantity_;
        weight_ = other.weight_;
        category = other.category;
        warehouseId_ = other.warehouseId_;
    }
    return *this;
}

Product::Product(Product&& other) noexcept
    : id(other.id), name(std::move(other.name)), price_(std::move(other.price_)),
      quantity_(std::move(other.quantity_)), weight_(std::move(other.weight_)),
      category(std::move(other.category)), warehouseId_(other.warehouseId_) {}

Product& Product::operator=(Product&& other) noexcept {
    if (this != &other) {
        id = other.id;
        name = std::move(other.name);
        price_ = std::move(other.price_);
        quantity_ = std::move(other.quantity_);
        weight_ = std::move(other.weight_);
        category = std::move(other.category);
        warehouseId_ = other.warehouseId_;
    }
    return *this;
}

void Product::changePrice(double newPrice) {
    price_ = Price(static_cast<int>(newPrice));
}

void Product::changeQuantity(int delta) {
    int newQty = quantity_.getValue() + delta;
    quantity_ = Quantity(newQty);
}

void Product::transferTo(Warehouse& targetWarehouse, int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Количество для переноса должно быть положительным");
    }
    if (amount > quantity_.getValue()) {
        throw std::invalid_argument("Недостаточно товара на исходном складе");
    }
    this->changeQuantity(-amount);
    auto movedProduct = this->clone();
    movedProduct->changeQuantity(amount - movedProduct->getQuantity());
    targetWarehouse.addProduct(std::move(movedProduct));
}

void Product::print() const {
    std::cout << "ID: " << id << ", " << name << " (" << category << "), "
              << "цена: " << price_.getValue() << " руб., кол-во: " << quantity_.getValue()
              << ", вес: " << weight_.getValue() << " кг, склад #" << warehouseId_;
    std::string extra = getExtraInfo();
    if (!extra.empty()) {
        std::cout << ", " << extra;
    }
    std::cout << "\n";
}

std::ostream& operator<<(std::ostream& os, const Product& product) {
    os << "Product[ID=" << product.getId()
       << ", name=" << product.getName()
       << ", category=" << product.getCategory()
       << ", price=" << product.getPrice()
       << ", qty=" << product.getQuantity()
       << ", weight=" << product.getWeight()
       << ", warehouse=#" << product.getWarehouseId() << "]";
    return os;
}

std::unique_ptr<Product> Product::parse(const std::string& line) {
    std::istringstream iss(line);
    std::string idStr, name, priceStr, qtyStr, weightStr, category;

    if (!std::getline(iss, idStr, ';') ||
        !std::getline(iss, name, ';') ||
        !std::getline(iss, priceStr, ';') ||
        !std::getline(iss, qtyStr, ';') ||
        !std::getline(iss, weightStr, ';') ||
        !std::getline(iss, category)) {
        throw std::invalid_argument("Ошибка разбора Product: неверный формат строки");
    }

    int id = std::stoi(idStr);
    int price = std::stoi(priceStr);
    int qty = std::stoi(qtyStr);
    double weight = std::stod(weightStr);

    if (category == "electronics") {
        return std::make_unique<Smartphone>(id, name, Price(price), Quantity(qty), Weight(weight));
    } else if (category == "clothing") {
        return std::make_unique<TShirt>(id, name, Price(price), Quantity(qty), Weight(weight));
    } else if (category == "food") {
        return std::make_unique<Milk>(id, name, Price(price), Quantity(qty), Weight(weight));
    }
    throw std::invalid_argument("Неизвестная категория товара: " + category);
}

