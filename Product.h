#pragma once
#include <string>

class Product
{
protected:
    static size_t nextId;
    std::string name;
    std::string id;

public:
    Product();
    Product(const std::string& name, const std::string& id);
    virtual ~Product() = default;

    Product(const Product& other);
    Product& operator=(const Product& other);
    Product(Product&& other) noexcept;
    Product& operator=(Product&& other) noexcept;

    const std::string& GetName() const;
    void SetName(const std::string& name);
    const std::string& GetId() const;
    void SetId(const std::string& id);

    static size_t GetNextId();
    static void ResetNextId(const size_t start = 0);

    virtual std::string ToString() const;
    virtual std::string GetSummary() const;

    bool operator==(const Product& other) const;
    bool operator!=(const Product& other) const;
};
