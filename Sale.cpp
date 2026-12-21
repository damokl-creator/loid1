#include "Sale.h"
#include <utility>

size_t Sale::nextId = 0;

Sale::Sale()
    : id("SALE-" + std::to_string(++nextId)), date(""), client(nullptr), totalAmount(0.0)
{
}

Sale::Sale(const std::string& date, std::shared_ptr<Client> client)
    : id("SALE-" + std::to_string(++nextId)), date(date), client(client), totalAmount(0.0)
{
}

Sale::Sale(const Sale& other)
    : id("SALE-" + std::to_string(++nextId)),
      date(other.date),
      client(other.client),
      items(other.items),
      totalAmount(other.totalAmount)
{
}

Sale& Sale::operator=(const Sale& other)
{
    if (this != &other)
    {
        date = other.date;
        client = other.client;
        items = other.items;
        totalAmount = other.totalAmount;
    }
    return *this;
}

Sale::Sale(Sale&& other) noexcept
    : id(std::move(other.id)),
      date(std::move(other.date)),
      client(std::move(other.client)),
      items(std::move(other.items)),
      totalAmount(other.totalAmount)
{
    other.id = "SALE-" + std::to_string(++nextId);
    other.client = nullptr;
    other.totalAmount = 0.0;
}

Sale& Sale::operator=(Sale&& other) noexcept
{
    if (this != &other)
    {
        date = std::move(other.date);
        client = std::move(other.client);
        items = std::move(other.items);
        totalAmount = other.totalAmount;
        other.client = nullptr;
        other.totalAmount = 0.0;
    }
    return *this;
}

const std::string& Sale::GetId() const
{
    return id;
}

const std::string& Sale::GetDate() const
{
    return date;
}

void Sale::SetDate(const std::string& d)
{
    date = d;
}

std::shared_ptr<Client> Sale::GetClient() const
{
    return client;
}

void Sale::SetClient(std::shared_ptr<Client> c)
{
    client = c;
}

void Sale::AddItem(std::shared_ptr<WarehouseProduct> product)
{
    if (product)
    {
        items.push_back(product);
        totalAmount = CalculateTotal();
    }
}

const std::vector<std::shared_ptr<WarehouseProduct>>& Sale::GetItems() const
{
    return items;
}

double Sale::CalculateTotal() const
{
    double sum = 0.0;
    for (const auto& item : items)
    {
        if (item)
        {
            sum += item->GetWholesalePrice() * item->GetQuantity();
        }
    }
    if (client && client->GetHasDiscount())
    {
        sum -= sum * (client->GetDiscountPercent() / 100.0);
    }
    return sum;
}

double Sale::GetTotalAmount() const
{
    return totalAmount;
}

void Sale::SetTotalAmount(const double amount)
{
    totalAmount = amount;
}

std::string Sale::ToString() const
{
    std::string res = "Продажа " + id + " от " + date + "\n";
    if (client)
    {
        res += "Клиент: " + client->GetName() + "\n";
    }
    res += "Состав заказа:\n";
    for (const auto& item : items)
    {
        if (item)
        {
            res += " - " + item->GetName() + " (" + std::to_string(item->GetQuantity()) + " шт.)\n";
        }
    }
    res += "Итоговая сумма (со скидкой): " + std::to_string(totalAmount) + " руб.";
    return res;
}

std::string Sale::GetSummary() const
{
    return "Продажа " + id + " | Дата: " + date + " | Сумма: " + std::to_string(totalAmount) + " руб.";
}

bool Sale::operator==(const Sale& other) const
{
    return id == other.id &&
           date == other.date &&
           client == other.client &&
           items == other.items &&
           totalAmount == other.totalAmount;
}

bool Sale::operator!=(const Sale& other) const
{
    return !(*this == other);
}
