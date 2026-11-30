#pragma once

#include <string>

/**
 * @brief Класс клиента (магазина)
 */
class Client
{
private:
    std::string name;
    std::string id;
    bool hasDiscount;
    double discountPercent;

public:
    Client();
    Client(const std::string& name, const std::string& id, const bool hasDiscount, const double discountPercent);
    ~Client() = default;

    Client(const Client& other);
    Client& operator=(const Client& other);
    Client(Client&& other) noexcept;
    Client& operator=(Client&& other) noexcept;

    const std::string& GetName() const;
    void SetName(const std::string& name);
    const std::string& GetId() const;
    void SetId(const std::string& id);
    bool GetHasDiscount() const;
    void SetHasDiscount(const bool hasDisc);
    double GetDiscountPercent() const;
    void SetDiscountPercent(const double percent);

    std::string ToString() const;
    std::string GetSummary() const;

    bool operator==(const Client& other) const;
    bool operator!=(const Client& other) const;
};