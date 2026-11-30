#pragma once

namespace miit::algebra
{
    /**
     * @brief Абстрактный генератор целых чисел
     */
    class Generator
    {
    public:
        virtual ~Generator() = default;
        virtual int generate() = 0;
    };
}