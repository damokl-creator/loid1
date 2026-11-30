#pragma once

#include <string>

/**
 * @brief Базовый класс для представления товара
 */
class Product
{
protected:
    static size_t nextId;
    std::string name;
    std::string id;

public:
    /**
     * @brief Конструктор по умолчанию с автоматической генерацией ключа
     */
    Product();

    /**
     * @brief Конструктор с параметрами
     * @param name Наименование товара
     * @param id Идентификатор (артикул)
     */
    Product(const std::string& name, const std::string& id);

    /**
     * @brief Виртуальный деструктор по умолчанию
     */
    virtual ~Product() = default;

    /**
     * @brief Конструктор копирования
     */
    Product(const Product& other);

    /**
     * @brief Оператор присваивания копированием
     */
    Product& operator=(const Product& other);

    /**
     * @brief Конструктор перемещения
     */
    Product(Product&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     */
    Product& operator=(Product&& other) noexcept;

    /**
     * @brief Получить наименование
     */
    const std::string& GetName() const;

    /**
     * @brief Установить наименование
     */
    void SetName(const std::string& name);

    /**
     * @brief Получить идентификатор
     */
    const std::string& GetId() const;

    /**
     * @brief Установить идентификатор
     */
    void SetId(const std::string& id);

    /**
     * @brief Получить текущее значение статического счетчика
     */
    static size_t GetNextId();

    /**
     * @brief Сбросить статический счетчик
     */
    static void ResetNextId(const size_t start = 0);

    /**
     * @brief Виртуальный метод строкового представления
     */
    virtual std::string ToString() const;

    /**
     * @brief Виртуальный метод получения сводной информации
     */
    virtual std::string GetSummary() const;

    /**
     * @brief Оператор проверки равенства
     */
    bool operator==(const Product& other) const;

    /**
     * @brief Оператор проверки неравенства
     */
    bool operator!=(const Product& other) const;
};