#pragma once

#include <string>
#include <vector>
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
    Client* client;
    std::vector<WarehouseProduct*> items;
    double totalAmount;

public:
    Sale();
    Sale(const std::string& date, Client* client);
    ~Sale() = default;

    Sale(const Sale& other);
    Sale& operator=(const Sale& other);
    Sale(Sale&& other) noexcept;
    Sale& operator=(Sale&& other) noexcept;

    const std::string& GetId() const;
    const std::string& GetDate() const;
    void SetDate(const std::string& date);
    Client* GetClient() const;
    void SetClient(Client* client);
    
    void AddItem(WarehouseProduct* product);
    const std::vector<WarehouseProduct*>& GetItems() const;

    double CalculateTotal() const;
    double GetTotalAmount() const;
    void SetTotalAmount(const double amount);

    std::string ToString() const;
    std::string GetSummary() const;

    bool operator==(const Sale& other) const;
    bool operator!=(const Sale& other) const;
};