#include <iostream>
#include "RandomGenerator.h"
#include "IStreamGenerator.h"
#include "ConstGenerator.h"
#include "Task1.h"
#include "Task2.h"

using namespace miit::algebra;

enum FillMethod { RANDOM = 1, MANUAL = 2, CONSTANT = 3 };

template <typename GeneratorType>
void runTasks(const size_t rows, const size_t cols, const GeneratorType& gen, bool manual)
{
    std::cout << "\n ЗАДАЧА 1 \n";
    Task1 task1(rows, cols, gen);
    std::cout << "Исходная матрица:\n" << task1.getMatrix();
    task1.solve();
    std::cout << "Результат задачи 1 (минимальный по модулю элемент столбца -> противоположный):\n"
              << task1.getMatrix();

    std::cout << "\n ЗАДАЧА 2 \n";
    if (manual)
        std::cout << "Введите элементы матрицы ещё раз для задачи 2:\n";

    Task2 task2(rows, cols, gen);
    std::cout << "Исходная матрица:\n" << task2.getMatrix();
    task2.solve();
    std::cout << "Результат задачи 2 (удалены строки с максимальными элементами):\n"
              << task2.getMatrix();
}

int main()
{
    int rowsInput = 0, colsInput = 0;
    std::cout << "Введите количество строк: ";
    std::cin >> rowsInput;
    std::cout << "Введите количество столбцов: ";
    std::cin >> colsInput;

    if (rowsInput <= 0 || colsInput <= 0)
    {
        std::cout << "Размеры матрицы должны быть положительными\n";
        return 1;
    }

    const size_t rows = static_cast<size_t>(rowsInput);
    const size_t cols = static_cast<size_t>(colsInput);

    std::cout << "Выберите способ заполнения:\n"
              << FillMethod::RANDOM   << " - Случайными числами\n"
              << FillMethod::MANUAL   << " - Вручную\n"
              << FillMethod::CONSTANT << " - Константным значением\n";
    int choiceInput = 0;
    std::cin >> choiceInput;

    FillMethod choice = static_cast<FillMethod>(choiceInput);

    switch (choice)
    {
    case FillMethod::RANDOM: {
        int min = 0, max = 0;
        std::cout << "Введите начало диапазона: ";
        std::cin >> min;
        std::cout << "Введите конец диапазона: ";
        std::cin >> max;
        RandomGenerator gen(min, max);
        runTasks(rows, cols, gen, false);
        break;
    }
    case FillMethod::MANUAL: {
        std::cout << "Введите элементы матрицы:\n";
        IStreamGenerator gen(std::cin);
        runTasks(rows, cols, gen, true);
        break;
    }
    case FillMethod::CONSTANT: {
        int val = 0;
        std::cout << "Введите константное значение: ";
        std::cin >> val;
        ConstGenerator gen(val);
        runTasks(rows, cols, gen, false);
        break;
    }
    default:
        std::cout << "Неверный выбор заполнения\n";
        return 1;
    }

    return 0;
}
