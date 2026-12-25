#pragma once
#include "Exercise.h"

namespace miit::algebra
{
    /**
     * @brief Задача 1: заменить минимальный по модулю элемент
     * каждого столбца на противоположный
     */
    class Task1 : public Exercise
    {
    public:
        Task1(const size_t r, const size_t c, const Generator& gen);
        void solve() override;
    };
}
