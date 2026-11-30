#include <iostream>
#include <vector>
#include "Product.h"
#include "WarehouseProduct.h"
#include "Client.h"
#include "Sale.h"
#include "Warehouse.h"

int main()
{
    // Демонстрация полиморфизма (коллекция базового типа)
    WarehouseProduct wp1("Сахар", "SUG-01", 50.0, 100, "Мешок 50 кг");
    WarehouseProduct wp2("Мука", "FLR-01", 40.0, 200, "Мешок 25 кг");
    
    std::vector<Product*> baseCollection = { &wp1, &wp2 };
    std::cout << "=== Демонстрация полиморфизма ===\n";
    for (const auto* p : baseCollection) {
        std::cout << p->ToString() << "\n";
    }
    std::cout << "\n";

    // Инициализация склада
    Warehouse warehouse;
    
    // Добавление товаров
    warehouse.AddProduct(&wp1);
    warehouse.AddProduct(&wp2);
    warehouse.AddProduct(new WarehouseProduct("Соль", "SLT-01", 15.0, 50, "Пачка 1 кг"));

    // Добавление клиентов
    Client c1("ООО Магнит", "CL-01", true, 10.0);
    Client c2("ИП Иванов", "CL-02", false, 0.0);
    Client c3("Пятерочка", "CL-03", true, 15.0);
    
    warehouse.AddClient(&c1);
    warehouse.AddClient(&c2);
    warehouse.AddClient(&c3);

    // Оформление продаж
    Sale* s1 = warehouse.RegisterSale("2026-11-20", &c1);
    s1->AddItem(&wp1); // 100 шт. сахара
    s1->AddItem(&wp2); // 200 шт. муки

    Sale* s2 = warehouse.RegisterSale("2026-11-25", &c2);
    s2->AddItem(new WarehouseProduct("Соль", "SLT-01", 15.0, 20, "Пачка 1 кг"));

    Sale* s3 = warehouse.RegisterSale("2026-11-28", &c3);
    s3->AddItem(&wp1); // 50 шт. сахара

    // ЗАДАНИЕ 1: Ассортимент на складе сейчас
    std::cout << "ЗАДАНИЕ 1\n";
    std::cout << warehouse.GetCurrentAssortment() << "\n";

    // ЗАДАНИЕ 2: Ассортимент, заказанный магазином (например, CL-01)
    std::cout << "ЗАДАНИЕ 2\n";
    std::cout << warehouse.GetClientAssortment("CL-01") << "\n";

    // ЗАДАНИЕ 3: Список продаж за период
    std::cout << "ЗАДАНИЕ 3\n";
    std::cout << warehouse.GetSalesReport("2026-11-01", "2026-11-30") << "\n";

    // ЗАДАНИЕ 4: Список клиентов со скидкой
    std::cout << "ЗАДАНИЕ 4\n";
    std::cout << warehouse.GetDiscountClients() << "\n";

    return 0;
}