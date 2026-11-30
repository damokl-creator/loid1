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
     */
    WarehouseProduct(const std::string& name, const std::string& id,
                     const double wholesalePrice, const int quantity,
                     const std::string& packagingType);

    virtual ~WarehouseProduct() override = default;

    WarehouseProduct(const WarehouseProduct& other);
    WarehouseProduct& operator=(const WarehouseProduct& other);
    WarehouseProduct(WarehouseProduct&& other) noexcept;
    WarehouseProduct& operator=(WarehouseProduct&& other) noexcept;

    double GetWholesalePrice() const;
    void SetWholesalePrice(const double price);

    int GetQuantity() const;
    void SetQuantity(const int qty);

    const std::string& GetPackagingType() const;
    void SetPackagingType(const std::string& type);

    std::string ToString() const override;
    std::string GetSummary() const override;

    bool operator==(const WarehouseProduct& other) const;
    bool operator!=(const WarehouseProduct& other) const;
};