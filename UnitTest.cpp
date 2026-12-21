#include "CppUnitTest.h"

#include <vector>
#include <string>
#include <stdexcept>

#include "Product.h"
#include "WarehouseProduct.h"
#include "Client.h"
#include "Sale.h"
#include "Warehouse.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Tests
{
    TEST_CLASS(ProductTests)
    {
    public:
        TEST_METHOD(ConstructorsAndGetters_Test)
        {
            Product p1;
            Assert::IsTrue(p1.GetName().empty());
            Assert::IsFalse(p1.GetId().empty());

            Product p2("Хлеб", "ID-1");
            Assert::AreEqual(std::string("Хлеб"), p2.GetName());
            Assert::AreEqual(std::string("ID-1"), p2.GetId());

            p1.SetName("Батон");
            p1.SetId("NEW-ID");
            Assert::AreEqual(std::string("Батон"), p1.GetName());
            Assert::AreEqual(std::string("NEW-ID"), p1.GetId());
        }

        TEST_METHOD(IdValidation_Test)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                Product p("Хлеб", "");
            });
            Product p;
            Assert::ExpectException<std::invalid_argument>([&]() {
                p.SetId("   ");
            });
        }

        TEST_METHOD(Equality_Test)
        {
            Product p1("Хлеб", "ID-1");
            Product p2("Хлеб", "ID-1");
            Product p3("Батон", "ID-2");
            Assert::IsTrue(p1 == p2);
            Assert::IsFalse(p1 != p2);
            Assert::IsTrue(p1 != p3);
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            Product orig("Хлеб", "ID-10");
            Product copy(orig);
            Assert::IsTrue(orig == copy);

            Product assigned;
            assigned = orig;
            Assert::IsTrue(orig == assigned);

            Product moved(std::move(copy));
            Assert::AreEqual(std::string("Хлеб"), moved.GetName());
        }
    };

    TEST_CLASS(WarehouseProductTests)
    {
    public:
        TEST_METHOD(ConstructorsAndGetters_Test)
        {
            WarehouseProduct wp("Сахар", "S-1", 50.0, 100, "Мешок");
            Assert::AreEqual(50.0, wp.GetWholesalePrice());
            Assert::AreEqual(100, wp.GetQuantity());
            Assert::AreEqual(std::string("Мешок"), wp.GetPackagingType());

            Product* base = &wp;
            Assert::IsTrue(base->ToString().find("Сахар") != std::string::npos);
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            WarehouseProduct orig("Сахар", "S-1", 50.0, 100, "Мешок");
            WarehouseProduct copy(orig);
            Assert::IsTrue(orig == copy);

            WarehouseProduct assigned;
            assigned = orig;
            Assert::IsTrue(orig == assigned);

            WarehouseProduct moved(std::move(copy));
            Assert::AreEqual(50.0, moved.GetWholesalePrice());
        }
    };

    TEST_CLASS(ClientTests)
    {
    public:
        TEST_METHOD(ConstructorsAndGetters_Test)
        {
            Client c("Магнит", "C-1", true, 10.0);
            Assert::AreEqual(std::string("Магнит"), c.GetName());
            Assert::IsTrue(c.GetHasDiscount());
            Assert::AreEqual(10.0, c.GetDiscountPercent());

            c.SetHasDiscount(false);
            Assert::IsFalse(c.GetHasDiscount());
        }
    };

    TEST_CLASS(SaleTests)
    {
    public:
        TEST_METHOD(SaleCalculation_Test)
        {
            Client c("Магнит", "C-1", true, 10.0);
            WarehouseProduct p1("Сахар", "S-1", 100.0, 10, "Мешок"); // 1000
            WarehouseProduct p2("Мука", "F-1", 50.0, 20, "Мешок");    // 1000

            Sale s("2026-11-20", &c);
            s.AddItem(&p1);
            s.AddItem(&p2);

            // Сумма без скидки 2000. Скидка 10% -> 1800
            Assert::AreEqual(1800.0, s.GetTotalAmount());
            Assert::IsTrue(s.ToString().find("1800") != std::string::npos);
        }
    };

    TEST_CLASS(WarehouseTests)
    {
    public:
        TEST_METHOD(Tasks_Test)
        {
            Warehouse wh;
            Client c1("Магнит", "C-1", true, 10.0);
            Client c2("Пятерочка", "C-2", false, 0.0);
            WarehouseProduct p1("Сахар", "S-1", 100.0, 10, "Мешок");

            wh.AddClient(&c1);
            wh.AddClient(&c2);
            wh.AddProduct(&p1);

            Sale* s = wh.RegisterSale("2026-11-20", &c1);
            s->AddItem(&p1);

            // Задание 1
            std::string assortment = wh.GetCurrentAssortment();
            Assert::IsTrue(assortment.find("Сахар") != std::string::npos);

            // Задание 2
            std::string clientAssortment = wh.GetClientAssortment("C-1");
            Assert::IsTrue(clientAssortment.find("Сахар") != std::string::npos);

            // Задание 3
            std::string salesReport = wh.GetSalesReport("2026-11-01", "2026-11-30");
            Assert::IsTrue(salesReport.find("SALE-") != std::string::npos);

            // Задание 4
            std::string discounts = wh.GetDiscountClients();
            Assert::IsTrue(discounts.find("Магнит") != std::string::npos);
            Assert::IsFalse(discounts.find("Пятерочка") != std::string::npos);
        }
    };
}