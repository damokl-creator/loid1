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
     * @brief Конструктор копирования (генерирует новый уникальный id)
     * @param other Копируемый объект
     */
    Product(const Product& other);

    /**
     * @brief Оператор присваивания копированием (сохраняет собственный id)
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    Product& operator=(const Product& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    Product(Product&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    Product& operator=(Product&& other) noexcept;

    /**
     * @brief Получить наименование
     * @return Константная ссылка на наименование
     */
    const std::string& GetName() const;

    /**
     * @brief Установить наименование
     * @param name Новое наименование
     */
    void SetName(const std::string& name);

    /**
     * @brief Получить идентификатор
     * @return Константная ссылка на идентификатор
     */
    const std::string& GetId() const;

    /**
     * @brief Установить идентификатор с проверкой на пустоту
     * @param id Новый идентификатор
     */
    void SetId(const std::string& id);

    /**
     * @brief Получить текущее значение статического счетчика ключей
     * @return Текущее значение счетчика
     */
    static size_t GetNextId();

    /**
     * @brief Сбросить статический счетчик ключей
     * @param start Начальное значение (по умолчанию 0)
     */
    static void ResetNextId(const size_t start = 0);

    /**
     * @brief Виртуальный метод строкового представления объекта
     * @return Строка с информацией о товаре
     */
    virtual std::string ToString() const;

    /**
     * @brief Виртуальный метод получения сводной информации
     * @return Строка со сводкой
     */
    virtual std::string GetSummary() const;

    /**
     * @brief Оператор проверки равенства объектов
     * @param other Объект для сравнения
     * @return true, если объекты равны, иначе false
     */
    bool operator==(const Product& other) const;

    /**
     * @brief Оператор проверки неравенства объектов
     * @param other Объект для сравнения
     * @return true, если объекты не равны, иначе false
     */
    bool operator!=(const Product& other) const;
};
