#pragma once
#include "Exercise.h"

namespace miit::algebra
{
    /**
     * @brief Задача 2: удалить все строки, содержащие
     * максимальные элементы матрицы
     */
    class Task2 : public Exercise
    {
    public:
        Task2(const size_t r, const size_t c, const Generator& gen);
        void solve() override;
    };
}
