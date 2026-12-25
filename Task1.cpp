#include "Task1.h"
#include <cmath>

miit::algebra::Task1::Task1(const size_t r, const size_t c, const Generator& gen)
    : Exercise(r, c, gen)
{
}

void miit::algebra::Task1::solve()
{
    const size_t r = matrix.getRows();
    const size_t c = matrix.getCols();
    if (r == 0 || c == 0) return;

    for (size_t j = 0; j < c; ++j)
    {
        int min_abs = std::abs(matrix[0][j]);
        for (size_t i = 1; i < r; ++i)
        {
            const int cur = std::abs(matrix[i][j]);
            if (cur < min_abs) min_abs = cur;
        }

        for (size_t i = 0; i < r; ++i)
        {
            if (std::abs(matrix[i][j]) == min_abs)
                matrix[i][j] = -matrix[i][j];
        }
    }
}
