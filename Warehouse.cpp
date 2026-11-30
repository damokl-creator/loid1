#include "Warehouse.h"
#include <utility>

Warehouse::Warehouse() {}
Warehouse::Warehouse(const Warehouse& other) : products(other.products), clients(other.clients), sales(other.sales) {}

Warehouse& Warehouse::operator=(const Warehouse& other)
{
    if (this != &other) {
        products = other.products; clients = other.clients; sales = other.sales;
    }
    return *this;
}

Warehouse::Warehouse(Warehouse&& other) noexcept
    : products(std::move(other.products)), clients(std::move(other.clients)), sales(std::move(other.sales)) {}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept
{
    if (this != &other) {
        products = std::move(other.products); clients = std::move(other.clients); sales = std::move(other.sales);
    }
    return *this;
}

void Warehouse::AddProduct(WarehouseProduct* product) { if (product) products.push_back(product); }
void Warehouse::AddClient(Client* client) { if (client) clients.push_back(client); }

Sale* Warehouse::RegisterSale(const std::string& date, Client* client)
{
    Sale* sale = new Sale(date, client);
    sales.push_back(sale);
    return sale;
}

std::string Warehouse::GetCurrentAssortment() const
{
    std::string res = "=== Товары на складе сейчас ===\n";
    if (products.empty()) return res + "Склад пуст.\n";
    for (const auto* p : products) {
        if (p && p->GetQuantity() > 0) res += p->GetSummary() + "\n";
    }
    return res;
}

std::string Warehouse::GetClientAssortment(const std::string& clientId) const
{
    std::string res = "=== Заказанный ассортимент для клиента " + clientId + " ===\n";
    bool found = false;
    for (const auto* s : sales) {
        if (s && s->GetClient() && s->GetClient()->GetId() == clientId) {
            for (const auto* item : s->GetItems()) {
                if (item) { res += item->GetSummary() + "\n"; found = true; }
            }
        }
    }
    if (!found) res += "Заказов не найдено.\n";
    return res;
}

std::string Warehouse::GetSalesReport(const std::string& startDate, const std::string& endDate) const
{
    std::string res = "=== Продажи за период с " + startDate + " по " + endDate + " ===\n";
    bool found = false;
    for (const auto* s : sales) {
        // Упрощенное сравнение строк (предполагается формат YYYY-MM-DD)
        if (s && s->GetDate() >= startDate && s->GetDate() <= endDate) {
            res += s->GetSummary() + "\n";
            found = true;
        }
    }
    if (!found) res += "Продаж за указанный период нет.\n";
    return res;
}

std::string Warehouse::GetDiscountClients() const
{
    std::string res = "=== Клиенты со скидкой ===\n";
    bool found = false;
    for (const auto* c : clients) {
        if (c && c->GetHasDiscount()) { res += c->GetSummary() + "\n"; found = true; }
    }
    if (!found) res += "Клиентов со скидкой нет.\n";
    return res;
}

size_t Warehouse::GetProductCount() const { return products.size(); }
size_t Warehouse::GetClientCount() const { return clients.size(); }
size_t Warehouse::GetSaleCount() const { return sales.size(); }

const std::vector<WarehouseProduct*>& Warehouse::GetProducts() const { return products; }
const std::vector<Client*>& Warehouse::GetClients() const { return clients; }
const std::vector<Sale*>& Warehouse::GetSales() const { return sales; }