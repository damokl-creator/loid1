#include "Warehouse.h"
#include <utility>

Warehouse::Warehouse()
{
}

Warehouse::Warehouse(const Warehouse& other)
    : products(other.products), clients(other.clients), sales(other.sales)
{
}

Warehouse& Warehouse::operator=(const Warehouse& other)
{
    if (this != &other)
    {
        products = other.products;
        clients = other.clients;
        sales = other.sales;
    }
    return *this;
}

Warehouse::Warehouse(Warehouse&& other) noexcept
    : products(std::move(other.products)),
      clients(std::move(other.clients)),
      sales(std::move(other.sales))
{
}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept
{
    if (this != &other)
    {
        products
