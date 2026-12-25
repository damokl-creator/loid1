#pragma once
#include "Generator.h"

namespace miit::algebra
{
    /**
     * @brief Генератор, возвращающий константное значение
     */
    class ConstGenerator : public Generator
    {
    private:
        int value;
    public:
        ConstGenerator(const int val = 0);
        int generate() override;
    };
}