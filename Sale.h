#pragma once

#include <string>
#include <vector>
#include <memory>
#include "Client.h"
#include "WarehouseProduct.h"

/**
 * @brief Класс продажи (оптовый отпуск)
 */
class Sale
{
private:
    static size_t nextId;
    std::string id;
    std::string date;
    std::shared_ptr<Client> client;
    std::vector<std::shared_ptr<WarehouseProduct>> items;
    double totalAmount;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    Sale();

    /**
     * @brief Конструктор с параметрами
     * @param date Дата продажи
     * @param client Указатель на клиента (умный)
     */
    Sale(const std::string& date, std::shared_ptr<Client> client);

    /**
     * @brief Деструктор по умолчанию
     */
    ~Sale() = default;

    /**
     * @brief Конструктор копирования (генерирует новый id)
     * @param other Копируемый объект
     */
    Sale(const Sale& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    Sale& operator=(const Sale& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    Sale(Sale&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    Sale& operator=(Sale&& other) noexcept;

    /**
     * @brief Получить идентификатор продажи
     * @return Константная ссылка на идентификатор
     */
    const std::string& GetId() const;

    /**
     * @brief Получить дату продажи
     * @return Константная ссылка на дату
     */
    const std::string& GetDate() const;

    /**
     * @brief Установить дату продажи
     * @param date Новая дата
     */
    void SetDate(const std::string& date);

    /**
     * @brief Получить клиента
     * @return Умный указатель на клиента
     */
    std::shared_ptr<Client> GetClient() const;

    /**
     * @brief Установить клиента
     * @param client Умный указатель на клиента
     */
    void SetClient(std::shared_ptr<Client> client);

    /**
     * @brief Добавить товар в продажу
     * @param product Умный указатель на товар
     */
    void AddItem(std::shared_ptr<WarehouseProduct> product);

    /**
     * @brief Получить список товаров в продаже
     * @return Константная ссылка на вектор товаров
     */
    const std::vector<std::shared_ptr<WarehouseProduct>>& GetItems() const;

    /**
     * @brief Рассчитать итоговую сумму с учетом скидки
     * @return Итоговая сумма
     */
    double CalculateTotal() const;

    /**
     * @brief Получить итоговую сумму
     * @return Итоговая сумма
     */
    double GetTotalAmount() const;

    /**
     * @brief Установить итоговую сумму
     * @param amount Новая сумма
     */
    void SetTotalAmount(const double amount);

    /**
     * @brief Строковое представление продажи
     * @return Строка с информацией о продаже
     */
    std::string ToString() const;

    /**
     * @brief Сводная информация о продаже
     * @return Краткая строка с описанием продажи
     */
    std::string GetSummary() const;

    /**
     * @brief Оператор проверки равенства продаж
     * @param other Продажа для сравнения
     * @return true, если продажи равны, иначе false
     */
    bool operator==(const Sale& other) const;

    /**
     * @brief Оператор проверки неравенства продаж
     * @param other Продажа для сравнения
     * @return true, если продажи не равны, иначе false
     */
    bool operator!=(const Sale& other) const;
};
