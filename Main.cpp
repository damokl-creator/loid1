#include <iostream>
#include "RandomGenerator.h"
#include "IStreamGenerator.h"
#include "ConstGenerator.h"
#include "Task1.h"
#include "Task2.h"

using namespace miit::algebra;

enum FillMethod { RANDOM = 1, MANUAL = 2, CONSTANT = 3 };

int main()
{
    size_t rows = 0, cols = 0;
    std::cout << "Введите количество строк: ";
    std::cin >> rows;
    std::cout << "Введите количество столбцов: ";
    std::cin >> cols;

    std::cout << "Выберите способ заполнения:\n"
              << FillMethod::RANDOM   << " - Случайными числами\n"
              << FillMethod::MANUAL   << " - Вручную\n"
              << FillMethod::CONSTANT << " - Константным значением\n";
    int choiceInput = 0;
    std::cin >> choiceInput;

    FillMethod choice = static_cast<FillMethod>(choiceInput);

    RandomGenerator randomGen(0, 0);
    IStreamGenerator streamGen(std::cin);
    ConstGenerator constGen(0);
    Generator* generator = nullptr;

    switch (choice)
    {
    case FillMethod::RANDOM: {
        int min = 0, max = 0;
        std::cout << "Введите начало диапазона: ";
        std::cin >> min;
        std::cout << "Введите конец диапазона: ";
        std::cin >> max;
        randomGen = RandomGenerator(min, max);
        generator = &randomGen;
        break;
    }
    case FillMethod::MANUAL: {
        std::cout << "Введите элементы матрицы:\n";
        generator = &streamGen;
        break;
    }
    case FillMethod::CONSTANT: {
        int val = 0;
        std::cout << "Введите константное значение: ";
        std::cin >> val;
        constGen = ConstGenerator(val);
        generator = &constGen;
        break;
    }
    default:
        std::cout << "Неверный выбор заполнения\n";
        return 1;
    }

    std::cout << "\n ЗАДАЧА 1 \n";
    Task1 task1(rows, cols, *generator);
    std::cout << "Исходная матрица:\n" << task1.getMatrix();
    task1.solve();
    std::cout << "Результат задачи 1 (минимальный по модулю элемент столбца -> противоположный):\n"
              << task1.getMatrix();

    std::cout << "\n ЗАДАЧА 2 \n";
    if (choice == FillMethod::MANUAL)
        std::cout << "Введите элементы матрицы ещё раз для задачи 2:\n";

    Task2 task2(rows, cols, *generator);
    std::cout << "Исходная матрица:\n" << task2.getMatrix();
    task2.solve();
    std::cout << "Результат задачи 2 (удалены строки с максимальными элементами):\n"
              << task2.getMatrix();

    return 0;
}