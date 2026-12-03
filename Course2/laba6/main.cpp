#define NOMINMAX
#pragma execution_character_set("utf-8")
#include <windows.h>

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// Рекурсивное вычисление факториала.
unsigned long long factorialRecursive(int n) {
    if (n < 0) {
        throw invalid_argument("Факториал отрицательного числа не определён");
    }
    if (n > 20) {
        throw overflow_error("Результат не помещается в unsigned long long");
    }
    if (n <= 1) {
        return 1;
    }
    return static_cast<unsigned long long>(n) * factorialRecursive(n - 1);
}

// Итеративное вычисление факториала для сравнения с рекурсивным.
unsigned long long factorialIterative(int n) {
    if (n < 0) {
        throw invalid_argument("Факториал отрицательного числа не определён");
    }
    if (n > 20) {
        throw overflow_error("Результат не помещается в unsigned long long");
    }

    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= static_cast<unsigned long long>(i);
    }
    return result;
}

// Наивное рекурсивное вычисление числа Фибоначчи.
unsigned long long fibonacciRecursive(int n) {
    if (n < 0) {
        throw invalid_argument("Номер числа Фибоначчи не может быть отрицательным");
    }
    if (n > 45) {
        throw invalid_argument("Для наивной рекурсии выберите n не больше 45");
    }
    if (n <= 1) {
        return static_cast<unsigned long long>(n);
    }
    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}

// Итеративное вычисление числа Фибоначчи.
unsigned long long fibonacciIterative(int n) {
    if (n < 0) {
        throw invalid_argument("Номер числа Фибоначчи не может быть отрицательным");
    }
    if (n > 92) {
        throw overflow_error("Результат не помещается в unsigned long long");
    }
    if (n <= 1) {
        return static_cast<unsigned long long>(n);
    }

    unsigned long long previous = 0;
    unsigned long long current = 1;

    for (int i = 2; i <= n; ++i) {
        const unsigned long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

// Рекурсивный алгоритм Евклида для поиска НОД.
unsigned long long gcdRecursive(unsigned long long a, unsigned long long b) {
    if (b == 0) {
        return a;
    }
    return gcdRecursive(b, a % b);
}

// Итеративный алгоритм Евклида для сравнения.
unsigned long long gcdIterative(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        const unsigned long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

// Рекурсивное решение задачи о Ханойских башнях.
void hanoi(int diskCount, char from, char to, char auxiliary, int& moveCount) {
    if (diskCount <= 0) {
        return;
    }

    hanoi(diskCount - 1, from, auxiliary, to, moveCount);

    ++moveCount;
    cout << "Ход " << moveCount << ": переместить диск " << diskCount
         << " с " << from << " на " << to << '\n';

    hanoi(diskCount - 1, auxiliary, to, from, moveCount);
}

// Счётчики операций сортировки.
struct SortStats {
    unsigned long long comparisons;
    unsigned long long swaps;

    SortStats() : comparisons(0), swaps(0) {}
};

// Оптимизированная пузырьковая сортировка.
// Считаются сравнения соседних элементов и фактические обмены.
SortStats bubbleSort(vector<int>& values) {
    SortStats stats;
    const size_t n = values.size();

    for (size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;

        for (size_t j = 0; j + 1 < n - i; ++j) {
            ++stats.comparisons;
            if (values[j] > values[j + 1]) {
                swap(values[j], values[j + 1]);
                ++stats.swaps;
                swapped = true;
            }
        }

        // Если за проход не было обменов, массив уже отсортирован.
        if (!swapped) {
            break;
        }
    }

    return stats;
}

// Сортировка вставками через соседние обмены.
// Такой вариант позволяет отдельно подсчитать фактические обмены.
SortStats insertionSort(vector<int>& values) {
    SortStats stats;

    for (size_t i = 1; i < values.size(); ++i) {
        size_t j = i;

        while (j > 0) {
            ++stats.comparisons;
            if (values[j - 1] > values[j]) {
                swap(values[j - 1], values[j]);
                ++stats.swaps;
                --j;
            } else {
                break;
            }
        }
    }

    return stats;
}

// Вывод результатов сравнения двух сортировок для одного набора данных.
void compareSorts(const string& dataName, const vector<int>& source) {
    vector<int> bubbleValues = source;
    vector<int> insertionValues = source;

    const SortStats bubbleStats = bubbleSort(bubbleValues);
    const SortStats insertionStats = insertionSort(insertionValues);

    if (!is_sorted(bubbleValues.begin(), bubbleValues.end()) ||
        !is_sorted(insertionValues.begin(), insertionValues.end())) {
        throw logic_error("Одна из сортировок завершилась с неверным результатом");
    }

    cout << "\n" << dataName << " (" << source.size() << " элементов)\n";
    cout << left << setw(24) << "Алгоритм"
         << right << setw(16) << "Сравнения"
         << setw(14) << "Обмены" << '\n';
    cout << string(54, '-') << '\n';

    cout << left << setw(24) << "Пузырьковая"
         << right << setw(16) << bubbleStats.comparisons
         << setw(14) << bubbleStats.swaps << '\n';

    cout << left << setw(24) << "Вставками"
         << right << setw(16) << insertionStats.comparisons
         << setw(14) << insertionStats.swaps << '\n';

    cout << "Проверка результата: обе сортировки выполнены правильно.\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    try {
        cout << "========== ЧАСТЬ 1. РЕКУРСИВНЫЕ АЛГОРИТМЫ ==========" << '\n';

        const int factorialNumber = 10;
        cout << "\n1. Факториал числа " << factorialNumber << '\n';
        cout << "Рекурсивно: " << factorialRecursive(factorialNumber) << '\n';
        cout << "Итеративно: " << factorialIterative(factorialNumber) << '\n';

        const int fibonacciIndex = 10;
        cout << "\n2. Число Фибоначчи F(" << fibonacciIndex << ")\n";
        cout << "Рекурсивно: " << fibonacciRecursive(fibonacciIndex) << '\n';
        cout << "Итеративно: " << fibonacciIterative(fibonacciIndex) << '\n';

        const unsigned long long firstNumber = 48;
        const unsigned long long secondNumber = 18;
        cout << "\n3. НОД чисел " << firstNumber << " и " << secondNumber << '\n';
        cout << "Рекурсивный алгоритм Евклида: "
             << gcdRecursive(firstNumber, secondNumber) << '\n';
        cout << "Итеративный алгоритм Евклида: "
             << gcdIterative(firstNumber, secondNumber) << '\n';

        const int diskCount = 3;
        int moveCount = 0;
        cout << "\n4. Ханойские башни (" << diskCount << " диска)\n";
        hanoi(diskCount, 'A', 'C', 'B', moveCount);
        cout << "Всего ходов: " << moveCount << '\n';

        cout << "\n========== ЧАСТЬ 2. СРАВНЕНИЕ СОРТИРОВОК ==========" << '\n';
        cout << "Для каждой сортировки подсчитываются сравнения и обмены.\n";

        const int elementCount = 1000;
        vector<int> sortedValues(elementCount);
        vector<int> reversedValues(elementCount);
        vector<int> mixedValues(elementCount);

        for (int i = 0; i < elementCount; ++i) {
            sortedValues[i] = i;
            reversedValues[i] = elementCount - i;
            // Детерминированная перестановка для воспроизводимого теста.
            mixedValues[i] = (i * 37 + 13) % elementCount;
        }

        compareSorts("Отсортированный массив", sortedValues);
        compareSorts("Массив в обратном порядке", reversedValues);
        compareSorts("Перемешанный массив", mixedValues);

        cout << "\n========== ПРОГРАММА ЗАВЕРШЕНА ==========" << '\n';
    } catch (const exception& error) {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
