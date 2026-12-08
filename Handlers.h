#pragma once
#include <string>
#include <memory>

class ShopFacade;
class CommandHistory;


class Handler {
protected:
    std::unique_ptr<Handler> nextHandler_;

   
    void reportError(ShopFacade& facade, const std::string& errorMessage) const;

public:
    virtual ~Handler() = default;

    void setNext(std::unique_ptr<Handler> next) {
        nextHandler_ = std::move(next);
    }

    virtual void handle(const std::string& input) = 0;
};


class SetLoggerHandler : public Handler {
private:
    ShopFacade& facade_;
public:
    explicit SetLoggerHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};


class SetFormatHandler : public Handler {
private:
    ShopFacade& facade_;
public:
    explicit SetFormatHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};


class AddProductHandler : public Handler {
private:
    ShopFacade& facade_;
public:
    explicit AddProductHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};

class ChangePriceHandler : public Handler {
private:
    ShopFacade& facade_;
public:
    explicit ChangePriceHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};

class CreateOrderHandler : public Handler {
private:
    ShopFacade& facade_;
public:
    explicit CreateOrderHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};

class CancelOrderHandler : public Handler {
private:
    ShopFacade& facade_;
public:
    explicit CancelOrderHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};

class UndoHandler : public Handler {
private:
    CommandHistory& history_;
public:
    explicit UndoHandler(CommandHistory& history) : history_(history) {}
    void handle(const std::string& input) override;
};

class RedoHandler : public Handler {
private:
    CommandHistory& history_;
public:
    explicit RedoHandler(CommandHistory& history) : history_(history) {}
    void handle(const std::string& input) override;
};

class StatusHandler : public Handler {
private:
    ShopFacade& facade_;
public:
    explicit StatusHandler(ShopFacade& facade) : facade_(facade) {}
    void handle(const std::string& input) override;
};
