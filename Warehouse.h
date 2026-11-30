#pragma once

#include <string>
#include <vector>
#include "WarehouseProduct.h"
#include "Client.h"
#include "Sale.h"

/**
 * @brief Управляющий класс склада
 */
class Warehouse
{
private:
    std::vector<WarehouseProduct*> products;
    std::vector<Client*> clients;
    std::vector<Sale*> sales;

public:
    Warehouse();
    ~Warehouse() = default;

    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);
    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;

    void AddProduct(WarehouseProduct* product);
    void AddClient(Client* client);
    Sale* RegisterSale(const std::string& date, Client* client);

    /**
     * @brief Выдавать ассортимент товара, находящегося на складе сейчас
     */
    std::string GetCurrentAssortment() const;

    /**
     * @brief Выдавать ассортимент товара, заказанного данным магазином
     */
    std::string GetClientAssortment(const std::string& clientId) const;

    /**
     * @brief Показывать список продаж за указанный период времени
     */
    std::string GetSalesReport(const std::string& startDate, const std::string& endDate) const;

    /**
     * @brief Показывать список клиентов, имеющих скидку
     */
    std::string GetDiscountClients() const;

    size_t GetProductCount() const;
    size_t GetClientCount() const;
    size_t GetSaleCount() const;

    const std::vector<WarehouseProduct*>& GetProducts() const;
    const std::vector<Client*>& GetClients() const;
    const std::vector<Sale*>& GetSales() const;
};