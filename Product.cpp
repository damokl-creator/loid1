#include "Product.h"
#include <utility>
#include <stdexcept>

size_t Product::nextId = 0;

Product::Product() : name(""), id(std::to_string(++nextId)) {}

Product::Product(const std::string& name, const std::string& id)
    : name(name), id(id)
{
    if (this->id.empty() || this->id.find_first_not_of(" \t\n\r") == std::string::npos)
        throw std::invalid_argument("ID не может быть пустым");
}

// Копия получает НОВЫЙ id
Product::Product(const Product& other)
    : name(other.name), id(std::to_string(++nextId)) {}

// При присваивании сохраняем собственный id (или генерируем новый, если пуст)
Product& Product::operator=(const Product& other)
{
    if (this != &other) {
        name = other.name;
        // не копируем чужой id — оставляем свой уникальный
        if (id.empty()) id = std::to_string(++nextId);
    }
    return *this;
}

Product::Product(Product&& other) noexcept
    : name(std::move(other.name)), id(std::move(other.id)) {
    other.id = std::to_string(++nextId);
}

Product& Product::operator=(Product&& other) noexcept
{
    if (this != &other) {
        name = std::move(other.name);
        // свой id не меняем
    }
    return *this;
}

const std::string& Product::GetName() const { return name; }
void Product::SetName(const std::string& n) { name = n; }
const std::string& Product::GetId() const { return id; }
void Product::SetId(const std::string& newId) {
    if (newId.empty() || newId.find_first_not_of(" \t\n\r") == std::string::npos)
        throw std::invalid_argument("ID не может быть пустым");
    id = newId;
}
size_t Product::GetNextId() { return nextId; }
void Product::ResetNextId(const size_t start) { nextId = start; }

std::string Product::ToString() const { return "Товар: " + name + " (Артикул: " + id + ")"; }
std::string Product::GetSummary() const { return name + " [" + id + "]"; }
bool Product::operator==(const Product& other) const { return name == other.name && id == other.id; }
bool Product::operator!=(const Product& other) const { return !(*this == other); }
