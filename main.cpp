#include "Warehouse.h"
#include "OrderManager.h"
#include "Deliveries.h"
#include "ShopMediator.h"
#include "ShopFacade.h"
#include "ShopSystem.h"
#include "LoggingProxy.h"
#include "ConsoleLogger.h"
#include "LogFormatters.h"
#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include <limits>
#include <cassert>

void printSummary(const ShopSystem& shopSystem) {
    std::cout << "Products: " << shopSystem.getWarehouse().size()
              << ", Orders: " << shopSystem.getOrderManager().getOrders().size()
              << ", Discounts: " << shopSystem.getActiveDiscounts().size() << "\n";
}

void runScenario1(ShopFacade& shop) {
    shop.processInput("add product Smartphone 100000 5");
    shop.processInput("create order 1");
    shop.processInput("save shop1.sav");
}

void runScenario2(ShopFacade& shop, ShopSystem& shopSystem) {
    shop.processInput("load shop1.sav");
    shop.processInput("status");
    printSummary(shopSystem);
}

void runScenario3(ShopFacade& shop, ShopSystem& shopSystem) {
    {
        std::fstream file("shop1.sav", std::ios::in | std::ios::out | std::ios::binary);
        if (!file.is_open()) {
            std::cout << "Run Scenario 1 first to create shop1.sav\n";
            return;
        }
        file.seekg(0, std::ios::end);
        std::streamoff size = file.tellg();
        if (size > 10) {
            file.seekg(size - 5);
            char c = 0;
            file.get(c);
            file.seekp(size - 5);
            file.put(c == 'X' ? 'Y' : 'X');
        }
    }
    shop.processInput("load shop1.sav");
    printSummary(shopSystem);
}

void runScenario4(ShopFacade& shop) {
    shop.processInput("save mid.sav");
    shop.processInput("change price Smartphone 90000");
    shop.processInput("status");
    shop.processInput("load mid.sav");
    shop.processInput("status");
}

void runScenario5(ShopFacade& shop, ShopSystem& shopSystem) {
    DiscountData discount;
    discount.type = "percent";
    discount.percent = 10.0;
    discount.cashbackRate = 0.0;
    discount.isActive = true;
    discount.validUntil = "2026-12-31";
    shopSystem.addDiscount(discount);

    shop.processInput("save promo.sav");
    shopSystem.clearDiscounts();
    shop.processInput("load promo.sav");
    shop.processInput("status");
    printSummary(shopSystem);
}

void runInteractiveMode(ShopFacade& shop) {
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line) || line == "exit") {
            break;
        }
        if (!line.empty()) {
            shop.processInput(line);
        }
    }
}

void runTests() {
    auto logger = std::make_shared<LoggingProxy>(
        std::make_unique<ConsoleLogger>(std::make_unique<TextFormatter>()),
        std::make_unique<TextFormatter>()
    );

    Warehouse wh(logger);
    OrderManager om(50, logger);
    PaymentSystem ps;
    DeliveryService ds;
    ShopMediator med(wh, om, ps, ds);
    ShopFacade facade(wh, med, logger);
    ShopSystem sys(wh, om);
    facade.setShopSystem(&sys);

   
    facade.processInput("add product Smartphone 50000 3");
    facade.processInput("create order 1");

    DiscountData disc;
    disc.type = "cashback";
    disc.percent = 0.0;
    disc.cashbackRate = 5.0;
    disc.isActive = true;
    disc.validUntil = "2026-12-31";
    sys.addDiscount(disc);

    ShopSettingsData settings;
    settings.maxActiveOrders = 50;
    settings.warehouseLoadLimit = 500;
    settings.defaultDeliveryType = "courier";
    settings.region = "SPB";
    settings.vatRate = 20.0;
    sys.setSettings(settings);


    ShopMemento m1 = sys.createMemento();
    facade.processInput("save test_all.sav");

    sys.clearDiscounts();
    ShopSettingsData changedSettings = settings;
    changedSettings.region = "MSK";
    sys.setSettings(changedSettings);
    assert(m1.getShopSettings().region == "SPB");

    facade.processInput("load test_all.sav");
    assert(sys.getWarehouse().size() == 1);
    assert(sys.getOrderManager().getOrders().size() == 1);
    assert(sys.getActiveDiscounts().size() == 1);
    assert(sys.getActiveDiscounts()[0].type == "cashback");
    assert(sys.getSettings().region == "SPB");
    assert(sys.getSettings().warehouseLoadLimit == 500);

  
    {
        std::fstream f("test_all.sav", std::ios::in | std::ios::out | std::ios::binary);
        assert(f.is_open());
        f.seekg(0, std::ios::end);
        std::streamoff len = f.tellg();
        f.seekp(len - 3);
        f.put('Z');
    }

    facade.processInput("load test_all.sav");
    assert(sys.getWarehouse().size() == 1);
    assert(sys.getOrderManager().getOrders().size() == 1);
    assert(sys.getActiveDiscounts().size() == 1);
    assert(sys.getSettings().region == "SPB");

    ShopMemento mCopy = sys.createMemento();
    ShopMemento mAssigned;
    mAssigned = mCopy;
    ShopSystem& sysRef = sys;
    sysRef.clearDiscounts();
    assert(sys.getActiveDiscounts().empty());
    assert(mCopy.getActiveDiscounts().size() == 1);
    assert(mAssigned.getActiveDiscounts().size() == 1);

    std::cout << "All tests passed.\n";
}


int main() {
    std::setlocale(LC_ALL, ".UTF8");

    auto logger = std::make_shared<LoggingProxy>(
        std::make_unique<ConsoleLogger>(std::make_unique<TextFormatter>()),
        std::make_unique<TextFormatter>()
    );

    Warehouse warehouse(logger);
    OrderManager orderManager(100, logger);
    PaymentSystem paymentSystem;
    DeliveryService deliveryService;
    ShopMediator mediator(warehouse, orderManager, paymentSystem, deliveryService);
    ShopFacade shop(warehouse, mediator, logger);

    ShopSystem shopSystem(warehouse, orderManager);
    shop.setShopSystem(&shopSystem);

    int choice = -1;
    while (true) {
        std::cout << "\n1. Сценарий 1 (Сохранение)\n"
                  << "2. Сценарий 2 (Загрузка)\n"
                  << "3. Сценарий 3 (Поврежденный файл)\n"
                  << "4. Сценарий 4 (Сохранение и откат цены)\n"
                  << "5. Сценарий 5 (Активные скидки)\n"
                  << "6. Ввод команд\n"
                  << "7. Автотесты\n"
                  << "0. Выход\n"
                  << "> ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                runScenario1(shop);
                break;
            case 2:
                runScenario2(shop, shopSystem);
                break;
            case 3:
                runScenario3(shop, shopSystem);
                break;
            case 4:
                runScenario4(shop);
                break;
            case 5:
                runScenario5(shop, shopSystem);
                break;
            case 6:
                runInteractiveMode(shop);
                break;
            case 7:
                runTests();
                break;

            default:
                break;
        }
    }

    return 0;
}
