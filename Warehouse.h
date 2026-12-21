#pragma once

#include <string>
#include <vector>
#include <memory>
#include "WarehouseProduct.h"
#include "Client.h"
#include "Sale.h"

/**
 * @brief Управляющий класс склада
 */
class Warehouse
{
private:
    std::vector<std::shared_ptr<WarehouseProduct>> products;
    std::vector<std::shared_ptr<Client>> clients;
    std::vector<std::shared_ptr<Sale>> sales;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    Warehouse();

    /**
     * @brief Деструктор по умолчанию
     */
    ~Warehouse() = default;

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    Warehouse(const Warehouse& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    Warehouse& operator=(const Warehouse& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    Warehouse(Warehouse&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    Warehouse& operator=(Warehouse&& other) noexcept;

    /**
     * @brief Добавить товар на склад
     * @param product Умный указатель на товар
     */
    void AddProduct(std::shared_ptr<WarehouseProduct> product);

    /**
     * @brief Добавить клиента
     * @param client Умный указатель на клиента
     */
    void AddClient(std::shared_ptr<Client> client);

    /**
     * @brief Оформить продажу
     * @param date Дата продажи
     * @param client Клиент
     * @return Умный указатель на созданную продажу
     */
    std::shared_ptr<Sale> RegisterSale(const std::string& date, std::shared_ptr<Client> client);

    /**
     * @brief Выдавать ассортимент товара, находящегося на складе сейчас
     * @return Строка со списком товаров
     */
    std::string GetCurrentAssortment() const;

    /**
     * @brief Выдавать ассортимент товара, заказанного данным магазином
     * @param clientId Идентификатор клиента
     * @return Строка со списком заказанных товаров
     */
    std::string GetClientAssortment(const std::string& clientId) const;

    /**
     * @brief Показывать список продаж за указанный период времени
     * @param startDate Начальная дата периода
     * @param endDate Конечная дата периода
     * @return Строка со списком продаж
     */
    std::string GetSalesReport(const std::string& startDate, const std::string& endDate) const;

    /**
     * @brief Показывать список клиентов, имеющих скидку
     * @return Строка со списком клиентов
     */
    std::string GetDiscountClients() const;

    /**
     * @brief Получить количество товаров
     * @return Число товаров на складе
     */
    size_t GetProductCount() const;

    /**
     * @brief Получить количество клиентов
     * @return Число клиентов
     */
    size_t GetClientCount() const;

    /**
     * @brief Получить количество продаж
     * @return Число продаж
     */
    size_t GetSaleCount() const;

    /**
     * @brief Получить список товаров
     * @return Константная ссылка на вектор товаров
     */
    const std::vector<std::shared_ptr<WarehouseProduct>>& GetProducts() const;

    /**
     * @brief Получить список клиентов
     * @return Константная ссылка на вектор клиентов
     */
    const std::vector<std::shared_ptr<Client>>& GetClients() const;

    /**
     * @brief Получить список продаж
     * @return Константная ссылка на вектор продаж
     */
    const std::vector<std::shared_ptr<Sale>>& GetSales() const;
};
