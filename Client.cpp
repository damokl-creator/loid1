#include "Client.h"
#include <utility>
#include <stdexcept>

size_t Client::nextId = 0;

Client::Client()
    : name(""), id("CL-" + std::to_string(++nextId)), hasDiscount(false), discountPercent(0.0)
{
}

Client::Client(const std::string& name, const std::string& id,
               const bool hasDiscount, const double discountPercent)
    : name(name), id(id), hasDiscount(hasDiscount), discountPercent(discountPercent)
{
    if (this->id.empty() || this->id.find_first_not_of(" \t\n\r") == std::string::npos)
    {
        throw std::invalid_argument("ID клиента не может быть пустым");
    }
}

Client::Client(const Client& other)
    : name(other.name),
      id("CL-" + std::to_string(++nextId)),
      hasDiscount(other.hasDiscount),
      discountPercent(other.discountPercent)
{
}

Client& Client::operator=(const Client& other)
{
    if (this != &other)
    {
        name = other.name;
        hasDiscount = other.hasDiscount;
        discountPercent = other.discountPercent;
    }
    return *this;
}

Client::Client(Client&& other) noexcept
    : name(std::move(other.name)),
      id(std::move(other.id)),
      hasDiscount(other.hasDiscount),
      discountPercent(other.discountPercent)
{
    other.hasDiscount = false;
    other.discountPercent = 0.0;
    other.id = "CL-" + std::to_string(++nextId);
}

Client& Client::operator=(Client&& other) noexcept
{
    if (this != &other)
    {
        name = std::move(other.name);
        hasDiscount = other.hasDiscount;
        discountPercent = other.discountPercent;
        other.hasDiscount = false;
        other.discountPercent = 0.0;
    }
    return *this;
}

const std::string& Client::GetName() const
{
    return name;
}

void Client::SetName(const std::string& n)
{
    name = n;
}

const std::string& Client::GetId() const
{
    return id;
}

void Client::SetId(const std::string& newId)
{
    if (newId.empty() || newId.find_first_not_of(" \t\n\r") == std::string::npos)
    {
        throw std::invalid_argument("Идентификатор (id) не может быть пустым");
    }
    id = newId;
}

bool Client::GetHasDiscount() const
{
    return hasDiscount;
}

void Client::SetHasDiscount(const bool hasDisc)
{
    hasDiscount = hasDisc;
}

double Client::GetDiscountPercent() const
{
    return discountPercent;
}

void Client::SetDiscountPercent(const double percent)
{
    discountPercent = percent;
}

std::string Client::ToString() const
{
    std::string res = "[Клиент] " + name + " (ID: " + id + ")";
    if (hasDiscount)
    {
        res += " | Скидка: " + std::to_string(discountPercent) + "%";
    }
    else
    {
        res += " | Без скидки";
    }
    return res;
}

std::string Client::GetSummary() const
{
    return name + (hasDiscount ? " (Со скидкой " + std::to_string(discountPercent) + "%)" : "");
}

bool Client::operator==(const Client& other) const
{
    return name == other.name &&
           id == other.id &&
           hasDiscount == other.hasDiscount &&
           discountPercent == other.discountPercent;
}

bool Client::operator!=(const Client& other) const
{
    return !(*this == other);
}
