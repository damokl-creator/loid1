#pragma once
#include "Matrix.h"
#include "Generator.h"

namespace miit::algebra
{
    /**
     * @brief Базовый абстрактный класс задания
     */
    class Exercise
    {
    protected:
        Matrix<int> matrix;
        Generator& generator;
    public:
        Exercise(const size_t r, const size_t c, const Generator& gen)
            : matrix(r, c), generator(gen)
        {
            matrix.fill(generator);
        }

        virtual ~Exercise() = default;
        virtual void solve() = 0;
        Matrix<int> getMatrix() const { return matrix; }
    };
}
