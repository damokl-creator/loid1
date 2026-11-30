#include "Task2.h"
#include <vector>

miit::algebra::Task2::Task2(const size_t r, const size_t c, Generator& gen)
    : Exercise(r, c, gen)
{
}

void miit::algebra::Task2::solve()
{
    const size_t r = matrix.getRows();
    const size_t c = matrix.getCols();
    if (r == 0 || c == 0) return;

    // 1. Находим глобальный максимум
    int global_max = matrix[0][0];
    for (size_t i = 0; i < r; ++i)
        for (size_t j = 0; j < c; ++j)
            if (matrix[i][j] > global_max)
                global_max = matrix[i][j];

    // 2. Отбираем строки, не содержащие максимум
    std::vector<std::vector<int>> kept;
    for (size_t i = 0; i < r; ++i)
    {
        bool has_max = false;
        for (size_t j = 0; j < c; ++j)
        {
            if (matrix[i][j] == global_max) { has_max = true; break; }
        }
        if (has_max) continue;

        std::vector<int> row;
        row.reserve(c);
        for (size_t j = 0; j < c; ++j)
            row.push_back(matrix[i][j]);
        kept.push_back(std::move(row));
    }

    // 3. Перестраиваем матрицу (у Matrix нет removeRow — используем конструктор)
    Matrix<int> rebuilt(kept.size(), c);
    for (size_t i = 0; i < kept.size(); ++i)
        for (size_t j = 0; j < c; ++j)
            rebuilt[i][j] = kept[i][j];

    matrix = std::move(rebuilt);
}