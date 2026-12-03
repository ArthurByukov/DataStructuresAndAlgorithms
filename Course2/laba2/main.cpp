#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>


#include <windows.h>


// Шаблонная функция из базовой части, вариант 4.
// Меняет значения двух переменных местами.
namespace lab {
template <typename T>
void swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}
} // namespace lab

// Примеры фрагментов из методички для анализа сложности.
// A: один цикл до n — O(n).
long long exampleA(const std::vector<int>& arr) {
    long long sum = 0;
    for (std::size_t i = 0; i < arr.size(); ++i) {
        sum += arr[i];
    }
    return sum;
}

// B: два вложенных цикла по n элементов — O(n^2).
long long exampleB(const std::vector<int>& arr) {
    long long count = 0;
    for (std::size_t i = 0; i < arr.size(); ++i) {
        for (std::size_t j = 0; j < arr.size(); ++j) {
            if (arr[i] == arr[j]) {
                ++count;
            }
        }
    }
    return count;
}

// C: индекс каждый раз умножается на 2 — O(log n).
int exampleC(int n) {
    int count = 0;
    for (int i = 1; i < n; i *= 2) {
        ++count;
    }
    return count;
}

// D: внешний цикл O(n), внутренний делит j пополам — O(n log n).
long long exampleD(int n) {
    long long count = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = n; j > 0; j /= 2) {
            ++count;
        }
    }
    return count;
}

// E: i проходит значения до квадратного корня из n — O(sqrt(n)).
int exampleE(int n) {
    int count = 0;
    for (int i = 0; 1LL * i * i < n; ++i) {
        ++count;
    }
    return count;
}

// Первая реализация Counter<T>: хранение пар в vector.
// Поиск значения выполняется последовательным просмотром.
template <typename T>
class Counter {
private:
    std::vector<std::pair<T, std::size_t> > counts;

public:
    // Добавляет одно значение или увеличивает его счётчик.
    // O(k), где k — количество различных значений.
    void add(const T& value) {
        for (std::size_t i = 0; i < counts.size(); ++i) {
            if (counts[i].first == value) {
                ++counts[i].second;
                return;
            }
        }
        counts.push_back(std::make_pair(value, 1));
    }

    // Возвращает число вхождений значения. O(k).
    std::size_t getCount(const T& value) const {
        for (std::size_t i = 0; i < counts.size(); ++i) {
            if (counts[i].first == value) {
                return counts[i].second;
            }
        }
        return 0;
    }

    // Очищает все записи. O(k) из-за уничтожения элементов.
    void reset() {
        counts.clear();
    }

    // Возвращает false, если счётчик пуст.
    // Иначе записывает самое частое значение и число его вхождений. O(k).
    bool getMostFrequent(T& value, std::size_t& frequency) const {
        if (counts.empty()) {
            return false;
        }

        std::size_t bestIndex = 0;
        for (std::size_t i = 1; i < counts.size(); ++i) {
            if (counts[i].second > counts[bestIndex].second) {
                bestIndex = i;
            }
        }

        value = counts[bestIndex].first;
        frequency = counts[bestIndex].second;
        return true;
    }
};

// Вторая реализация для экспериментального сравнения:
// unordered_map обеспечивает в среднем константный поиск по ключу.
// Для T должен быть доступен std::hash<T> и оператор ==.
template <typename T>
class HashCounter {
private:
    std::unordered_map<T, std::size_t> counts;

public:
    // Среднее O(1), худшее O(k) при большом числе коллизий.
    void add(const T& value) {
        ++counts[value];
    }

    // Среднее O(1), худшее O(k).
    std::size_t getCount(const T& value) const {
        typename std::unordered_map<T, std::size_t>::const_iterator it = counts.find(value);
        if (it == counts.end()) {
            return 0;
        }
        return it->second;
    }

    // O(k): удаляются все сохранённые пары.
    void reset() {
        counts.clear();
    }

    // O(k): необходимо просмотреть все различные значения.
    bool getMostFrequent(T& value, std::size_t& frequency) const {
        if (counts.empty()) {
            return false;
        }

        typename std::unordered_map<T, std::size_t>::const_iterator best = counts.begin();
        for (typename std::unordered_map<T, std::size_t>::const_iterator it = counts.begin();
             it != counts.end(); ++it) {
            if (it->second > best->second) {
                best = it;
            }
        }

        value = best->first;
        frequency = best->second;
        return true;
    }
};

// Возвращает медиану трёх замеров времени добавления n уникальных целых чисел.
// Время измеряется только внутри цикла добавления.
template <typename CounterType>
double benchmarkAdd(int n) {
    std::vector<double> measurements;

    for (int repetition = 0; repetition < 3; ++repetition) {
        CounterType counter;

        const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) {
            counter.add(i);
        }
        const std::chrono::steady_clock::time_point finish = std::chrono::steady_clock::now();

        // Контрольное чтение выполняется за пределами измеряемого участка.
        volatile std::size_t check = counter.getCount(n / 2);
        (void)check;

        const double elapsed = std::chrono::duration<double, std::micro>(finish - start).count();
        measurements.push_back(elapsed);
    }

    std::sort(measurements.begin(), measurements.end());
    return measurements[measurements.size() / 2];
}

void demonstrateSwap() {
    std::cout << "=== Шаблонная функция swap ===\n";

    int first = 5;
    int second = 12;
    lab::swap(first, second);
    std::cout << "int: " << first << " и " << second << "\n";

    double firstDouble = 2.5;
    double secondDouble = 7.8;
    lab::swap(firstDouble, secondDouble);
    std::cout << "double: " << firstDouble << " и " << secondDouble << "\n";

    std::string firstText = "Привет";
    std::string secondText = "Мир";
    lab::swap(firstText, secondText);
    std::cout << "string: " << firstText << " и " << secondText << "\n";
    std::cout << "Сложность swap: O(1) по числу операций присваивания.\n\n";
}

void demonstrateComplexityExamples() {
    std::cout << "=== Анализ фрагментов кода из методички ===\n";

    const std::vector<int> sample = {1, 2, 2, 3, 3, 3};
    const int n = 8;

    std::cout << "A: результат = " << exampleA(sample) << ", сложность O(n)\n";
    std::cout << "B: результат = " << exampleB(sample) << ", сложность O(n^2)\n";
    std::cout << "C: число итераций = " << exampleC(n) << ", сложность O(log n)\n";
    std::cout << "D: число итераций = " << exampleD(n) << ", сложность O(n log n)\n";
    std::cout << "E: число итераций = " << exampleE(n) << ", сложность O(sqrt(n))\n\n";
}

void demonstrateCounters() {
    std::cout << "=== Проверка Counter<int> и HashCounter<int> ===\n";

    const int values[] = {4, 2, 4, 7, 2, 4, 9};
    const std::size_t valueCount = sizeof(values) / sizeof(values[0]);

    Counter<int> linearCounter;
    HashCounter<int> hashCounter;

    for (std::size_t i = 0; i < valueCount; ++i) {
        linearCounter.add(values[i]);
        hashCounter.add(values[i]);
    }

    std::cout << "Количество числа 4 (vector): " << linearCounter.getCount(4) << "\n";
    std::cout << "Количество числа 4 (unordered_map): " << hashCounter.getCount(4) << "\n";

    int mostFrequentValue = 0;
    std::size_t frequency = 0;

    if (linearCounter.getMostFrequent(mostFrequentValue, frequency)) {
        std::cout << "Самое частое значение (vector): " << mostFrequentValue
                  << ", количество: " << frequency << "\n";
    }

    if (hashCounter.getMostFrequent(mostFrequentValue, frequency)) {
        std::cout << "Самое частое значение (unordered_map): " << mostFrequentValue
                  << ", количество: " << frequency << "\n";
    }

    linearCounter.reset();
    hashCounter.reset();
    std::cout << "После reset, количество числа 4 (vector): "
              << linearCounter.getCount(4) << "\n";
    std::cout << "После reset, количество числа 4 (unordered_map): "
              << hashCounter.getCount(4) << "\n";

    if (!linearCounter.getMostFrequent(mostFrequentValue, frequency)) {
        std::cout << "Пустой Counter: getMostFrequent вернул false.\n";
    }

    std::cout << "\n=== Проверка шаблона со строками ===\n";
    Counter<std::string> words;
    words.add("яблоко");
    words.add("груша");
    words.add("яблоко");
    std::cout << "Слово 'яблоко' встречается: " << words.getCount("яблоко") << " раз(а).\n";
}

void runPerformanceComparison() {
    std::cout << "\n=== Сравнение двух реализаций Counter (мкс) ===\n";
    std::cout << "Замеряется добавление N уникальных чисел; для каждой строки берётся медиана 3 запусков.\n";
    std::cout << std::left << std::setw(12) << "N"
              << std::setw(24) << "Counter / vector"
              << std::setw(28) << "HashCounter / unordered_map" << "\n";

    const int sizes[] = {1000, 3000, 6000, 10000};
    for (std::size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        const int n = sizes[i];
        const double linearTime = benchmarkAdd<Counter<int> >(n);
        const double hashTime = benchmarkAdd<HashCounter<int> >(n);

        std::cout << std::left << std::setw(12) << n
                  << std::setw(24) << std::fixed << std::setprecision(2) << linearTime
                  << std::setw(28) << std::fixed << std::setprecision(2) << hashTime << "\n";
    }

    std::cout << "\nТеоретически: vector-реализация выполняет поиск при каждом добавлении (O(n^2) для N уникальных значений),\n"
              << "а unordered_map в среднем добавляет значения за O(1), поэтому вся серия имеет среднюю сложность O(n).\n";
    std::cout << "Фактические значения зависят от компьютера, компилятора и режима сборки.\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    demonstrateComplexityExamples();
    demonstrateSwap();
    demonstrateCounters();
    runPerformanceComparison();

    return 0;
}
