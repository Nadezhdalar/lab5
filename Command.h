#pragma once

#include <string>
#include <vector>
#include <memory>


class ShopFacade;

class Command {
protected:
    ShopFacade& facade_; 

public:
    explicit Command(ShopFacade& facade) : facade_(facade) {}

    
    virtual ~Command() = default;

   
    virtual void execute() = 0;

    
    virtual std::string getName() const = 0;
};

class CommandHistory {
private:
    std::vector<std::unique_ptr<Command>> history_;

public:
    CommandHistory() = default;

    
    void push(std::unique_ptr<Command> command);

   
    const Command* getLastCommand() const;

    size_t size() const;
    void printHistory() const;
};
