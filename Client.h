#pragma once

#include <string>

/**
 * @brief Класс клиента (магазина)
 */
class Client
{
private:
    static size_t nextId;
    std::string name;
    std::string id;
    bool hasDiscount;
    double discountPercent;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    Client();

    /**
     * @brief Конструктор с параметрами
     * @param name Наименование клиента
     * @param id Идентификатор клиента
     * @param hasDiscount Признак наличия скидки
     * @param discountPercent Процент скидки
     */
    Client(const std::string& name, const std::string& id,
           const bool hasDiscount, const double discountPercent);

    /**
     * @brief Деструктор по умолчанию
     */
    ~Client() = default;

    /**
     * @brief Конструктор копирования (генерирует новый id)
     * @param other Копируемый объект
     */
    Client(const Client& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    Client& operator=(const Client& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    Client(Client&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    Client& operator=(Client&& other) noexcept;

    /**
     * @brief Получить наименование клиента
     * @return Константная ссылка на наименование
     */
    const std::string& GetName() const;

    /**
     * @brief Установить наименование клиента
     * @param name Новое наименование
     */
    void SetName(const std::string& name);

    /**
     * @brief Получить идентификатор клиента
     * @return Константная ссылка на идентификатор
     */
    const std::string& GetId() const;

    /**
     * @brief Установить идентификатор клиента
     * @param id Новый идентификатор
     */
    void SetId(const std::string& id);

    /**
     * @brief Получить признак наличия скидки
     * @return true, если скидка есть
     */
    bool GetHasDiscount() const;

    /**
     * @brief Установить признак наличия скидки
     * @param hasDisc Новое значение признака
     */
    void SetHasDiscount(const bool hasDisc);

    /**
     * @brief Получить процент скидки
     * @return Процент скидки
     */
    double GetDiscountPercent() const;

    /**
     * @brief Установить процент скидки
     * @param percent Новый процент скидки
     */
    void SetDiscountPercent(const double percent);

    /**
     * @brief Строковое представление клиента
     * @return Строка с информацией о клиенте
     */
    std::string ToString() const;

    /**
     * @brief Сводная информация о клиенте
     * @return Строка со сводкой
     */
    std::string GetSummary() const;

    /**
     * @brief Оператор проверки равенства клиентов
     * @param other Клиент для сравнения
     * @return true, если клиенты равны, иначе false
     */
    bool operator==(const Client& other) const;

    /**
     * @brief Оператор проверки неравенства клиентов
     * @param other Клиент для сравнения
     * @return true, если клиенты не равны, иначе false
     */
    bool operator!=(const Client& other) const;
};
