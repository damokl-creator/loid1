#include "WarehouseProduct.h"
#include <utility>

WarehouseProduct::WarehouseProduct() : Product(), wholesalePrice(0.0), quantity(0), packagingType("") {}

WarehouseProduct::WarehouseProduct(const std::string& name, const std::string& id,
                                   const double wholesalePrice, const int quantity,
                                   const std::string& packagingType)
    : Product(name, id), wholesalePrice(wholesalePrice), quantity(quantity), packagingType(packagingType) {}

// Копия — вызывается Product(other) -> получает новый id
WarehouseProduct::WarehouseProduct(const WarehouseProduct& other)
    : Product(other), wholesalePrice(other.wholesalePrice), quantity(other.quantity), packagingType(other.packagingType) {}

WarehouseProduct& WarehouseProduct::operator=(const WarehouseProduct& other)
{
    if (this != &other) {
        Product::operator=(other);
        wholesalePrice = other.wholesalePrice;
        quantity = other.quantity;
        packagingType = other.packagingType;
    }
    return *this;
}

WarehouseProduct::WarehouseProduct(WarehouseProduct&& other) noexcept
    : Product(std::move(other)), wholesalePrice(other.wholesalePrice), quantity(other.quantity), packagingType(std::move(other.packagingType)) {
    other.wholesalePrice = 0.0; other.quantity = 0;
}

WarehouseProduct& WarehouseProduct::operator=(WarehouseProduct&& other) noexcept
{
    if (this != &other) {
        Product::operator=(std::move(other));
        wholesalePrice = other.wholesalePrice;
        quantity = other.quantity;
        packagingType = std::move(other.packagingType);
        other.wholesalePrice = 0.0; other.quantity = 0;
    }
    return *this;
}

double WarehouseProduct::GetWholesalePrice() const { return wholesalePrice; }
void WarehouseProduct::SetWholesalePrice(const double price) { wholesalePrice = price; }
int WarehouseProduct::GetQuantity() const { return quantity; }
void WarehouseProduct::SetQuantity(const int qty) { quantity = qty; }
const std::string& WarehouseProduct::GetPackagingType() const { return packagingType; }
void WarehouseProduct::SetPackagingType(const std::string& type) { packagingType = type; }

std::string WarehouseProduct::ToString() const {
    return "[Товар на складе] " + name + " (Артикул: " + id + ") | Опт. цена: " + std::to_string(wholesalePrice) +
           " | Кол-во: " + std::to_string(quantity) + " | Фасовка: " + packagingType;
}
std::string WarehouseProduct::GetSummary() const {
    return "Товар: " + name + " | Остаток: " + std::to_string(quantity) + " | Цена: " + std::to_string(wholesalePrice);
}
bool WarehouseProduct::operator==(const WarehouseProduct& other) const {
    return Product::operator==(other) && wholesalePrice == other.wholesalePrice && quantity == other.quantity && packagingType == other.packagingType;
}
bool WarehouseProduct::operator!=(const WarehouseProduct& other) const { return !(*this == other); }
