#pragma once

#include "Product.h"

/**
 * @brief Класс товара на складе (наследник Product)
 */
class WarehouseProduct : public Product
{
private:
    double wholesalePrice;
    int quantity;
    std::string packagingType;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    WarehouseProduct();

    /**
     * @brief Конструктор с параметрами
     * @param name Наименование товара
     * @param id Идентификатор (артикул)
     * @param wholesalePrice Оптовая цена
     * @param quantity Количество на складе
     * @param packagingType Тип фасовки
     */
    WarehouseProduct(const std::string& name, const std::string& id,
                     const double wholesalePrice, const int quantity,
                     const std::string& packagingType);

    /**
     * @brief Виртуальный деструктор по умолчанию
     */
    virtual ~WarehouseProduct() override = default;

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    WarehouseProduct(const WarehouseProduct& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    WarehouseProduct& operator=(const WarehouseProduct& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    WarehouseProduct(WarehouseProduct&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    WarehouseProduct& operator=(WarehouseProduct&& other) noexcept;

    /**
     * @brief Получить оптовую цену
     * @return Оптовая цена
     */
    double GetWholesalePrice() const;

    /**
     * @brief Установить оптовую цену
     * @param price Новая оптовая цена
     */
    void SetWholesalePrice(const double price);

    /**
     * @brief Получить количество на складе
     * @return Количество единиц
     */
    int GetQuantity() const;

    /**
     * @brief Установить количество на складе
     * @param qty Новое количество
     */
    void SetQuantity(const int qty);

    /**
     * @brief Получить тип фасовки
     * @return Константная ссылка на строку типа фасовки
     */
    const std::string& GetPackagingType() const;

    /**
     * @brief Установить тип фасовки
     * @param type Новый тип фасовки
     */
    void SetPackagingType(const std::string& type);

    /**
     * @brief Полная строковая информация о товаре на складе
     * @return Строка с подробной информацией
     */
    std::string ToString() const override;

    /**
     * @brief Сводная информация о товаре на складе
     * @return Строка со сводкой для отчетов
     */
    std::string GetSummary() const override;

    /**
     * @brief Оператор проверки равенства товаров на складе
     * @param other Товар для сравнения
     * @return true, если товары равны, иначе false
     */
    bool operator==(const WarehouseProduct& other) const;

    /**
     * @brief Оператор проверки неравенства товаров на складе
     * @param other Товар для сравнения
     * @return true, если товары не равны, иначе false
     */
    bool operator!=(const WarehouseProduct& other) const;
};
