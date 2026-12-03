#include <algorithm>
#include <chrono>
#include <clocale>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

struct SortStats {
    unsigned long long comparisons = 0;
    unsigned long long swaps = 0;
    unsigned long long moves = 0;
};

void countedSwap(int& a, int& b, SortStats& stats) {
    if (&a == &b) return;
    swap(a, b);
    ++stats.swaps;
    stats.moves += 3;
}

// Выбор медианы первого, среднего и последнего элементов.
int choosePivot(const vector<int>& arr, int low, int high, SortStats& stats) {
    int a = arr[low];
    int b = arr[low + (high - low) / 2];
    int c = arr[high];

    ++stats.comparisons;
    if (a > b) swap(a, b);
    ++stats.comparisons;
    if (b > c) swap(b, c);
    ++stats.comparisons;
    if (a > b) swap(a, b);

    return b;
}

// Разбиение Хоара с подсчётом сравнений и обменов.
int partition(vector<int>& arr, int low, int high, SortStats& stats) {
    const int pivot = choosePivot(arr, low, high, stats);
    int i = low - 1;
    int j = high + 1;

    while (true) {
        do {
            ++i;
            ++stats.comparisons;
        } while (arr[i] < pivot);

        do {
            --j;
            ++stats.comparisons;
        } while (arr[j] > pivot);

        if (i >= j) return j;
        countedSwap(arr[i], arr[j], stats);
    }
}

void quickSort(vector<int>& arr, int low, int high, SortStats& stats) {
    if (low >= high) return;

    const int split = partition(arr, low, high, stats);
    quickSort(arr, low, split, stats);
    quickSort(arr, split + 1, high, stats);
}

// Слияние двух отсортированных частей.
void merge(vector<int>& arr, vector<int>& buffer,
           int left, int middle, int right, SortStats& stats) {
    int i = left;
    int j = middle + 1;
    int k = left;

    while (i <= middle && j <= right) {
        ++stats.comparisons;
        if (arr[i] <= arr[j]) {
            buffer[k++] = arr[i++];
        } else {
            buffer[k++] = arr[j++];
        }
        ++stats.moves;
    }

    while (i <= middle) {
        buffer[k++] = arr[i++];
        ++stats.moves;
    }

    while (j <= right) {
        buffer[k++] = arr[j++];
        ++stats.moves;
    }

    for (int index = left; index <= right; ++index) {
        arr[index] = buffer[index];
        ++stats.moves;
    }
}

void mergeSort(vector<int>& arr, vector<int>& buffer,
               int left, int right, SortStats& stats) {
    if (left >= right) return;

    const int middle = left + (right - left) / 2;
    mergeSort(arr, buffer, left, middle, stats);
    mergeSort(arr, buffer, middle + 1, right, stats);
    merge(arr, buffer, left, middle, right, stats);
}

void mergeSort(vector<int>& arr, SortStats& stats) {
    if (arr.empty()) return;
    vector<int> buffer(arr.size());
    mergeSort(arr, buffer, 0, static_cast<int>(arr.size()) - 1, stats);
}

long long measureQuickSort(const vector<int>& source, int repetitions = 5) {
    vector<long long> times;
    times.reserve(repetitions);

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        vector<int> data = source;
        SortStats stats;
        const auto start = chrono::steady_clock::now();
        if (!data.empty())
            quickSort(data, 0, static_cast<int>(data.size()) - 1, stats);
        const auto finish = chrono::steady_clock::now();

        if (!is_sorted(data.begin(), data.end())) {
            cerr << "Ошибка: Quick Sort не отсортировал массив.\n";
            exit(1);
        }

        times.push_back(chrono::duration_cast<chrono::microseconds>(
            finish - start).count());
    }

    sort(times.begin(), times.end());
    return times[times.size() / 2];
}

long long measureMergeSort(const vector<int>& source, int repetitions = 5) {
    vector<long long> times;
    times.reserve(repetitions);

    for (int repetition = 0; repetition < repetitions; ++repetition) {
        vector<int> data = source;
        SortStats stats;
        const auto start = chrono::steady_clock::now();
        mergeSort(data, stats);
        const auto finish = chrono::steady_clock::now();

        if (!is_sorted(data.begin(), data.end())) {
            cerr << "Ошибка: Merge Sort не отсортировал массив.\n";
            exit(1);
        }

        times.push_back(chrono::duration_cast<chrono::microseconds>(
            finish - start).count());
    }

    sort(times.begin(), times.end());
    return times[times.size() / 2];
}

int main() {
#ifdef _WIN32
    // Переключаем консоль Windows на UTF-8 для корректного ввода и вывода кириллицы.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");
#else
    // Используем локаль системы (обычно UTF-8 в современных Linux/macOS).
    setlocale(LC_ALL, "");
#endif

    mt19937 generator(42);
    uniform_int_distribution<int> distribution(-100000, 100000);

    cout << "Лабораторная работа №7. Вариант 4 (средний уровень)\n";
    cout << "Quick Sort и Merge Sort: сравнение на случайных массивах\n\n";

    cout << "1. Подсчёт операций на случайных массивах\n";
    cout << left << setw(10) << "Размер"
         << setw(18) << "Алгоритм"
         << right << setw(18) << "Сравнения"
         << setw(15) << "Обмены"
         << setw(15) << "Перемещения" << '\n';

    for (int n : {100, 1000, 10000}) {
        vector<int> source(n);
        for (int& value : source) value = distribution(generator);

        vector<int> quickData = source;
        SortStats quickStats;
        quickSort(quickData, 0, static_cast<int>(quickData.size()) - 1, quickStats);

        vector<int> mergeData = source;
        SortStats mergeStats;
        mergeSort(mergeData, mergeStats);

        if (!is_sorted(quickData.begin(), quickData.end()) ||
            !is_sorted(mergeData.begin(), mergeData.end())) {
            cerr << "Ошибка проверки сортировки.\n";
            return 1;
        }

        cout << left << setw(10) << n << setw(18) << "Quick Sort"
             << right << setw(18) << quickStats.comparisons
             << setw(15) << quickStats.swaps
             << setw(15) << quickStats.moves << '\n';

        cout << left << setw(10) << n << setw(18) << "Merge Sort"
             << right << setw(18) << mergeStats.comparisons
             << setw(15) << mergeStats.swaps
             << setw(15) << mergeStats.moves << '\n';
    }

    cout << "\n2. Сравнение времени выполнения\n";
    cout << "Медиана пяти запусков, микросекунды\n";
    cout << left << setw(10) << "Размер"
         << right << setw(18) << "Quick Sort"
         << setw(18) << "Merge Sort" << '\n';

    // Отдельный генератор сохраняет одинаковые исходные данные для замеров.
    mt19937 benchmarkGenerator(2026);
    for (int n : {100, 1000, 10000}) {
        vector<int> source(n);
        for (int& value : source) value = distribution(benchmarkGenerator);

        const long long quickTime = measureQuickSort(source);
        const long long mergeTime = measureMergeSort(source);

        cout << left << setw(10) << n
             << right << setw(18) << quickTime
             << setw(18) << mergeTime << '\n';
    }

    cout << "\nПроверка завершена: оба алгоритма корректно отсортировали массивы.\n";
    return 0;
}
