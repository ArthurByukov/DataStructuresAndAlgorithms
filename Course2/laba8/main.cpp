#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace std;
using namespace chrono;

int lastOccurrence(const vector<int>& values, int target) {
    int left = 0;
    int right = static_cast<int>(values.size()) - 1;
    int result = -1;

    while (left <= right) {
        int middle = left + (right - left) / 2;
        if (values[middle] == target) {
            result = middle;
            left = middle + 1;
        } else if (values[middle] < target) {
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }

    return result;
}

bool isPrime(int value) {
    if (value < 2) return false;
    if (value % 2 == 0) return value == 2;
    for (int divisor = 3; divisor * divisor <= value; divisor += 2) {
        if (value % divisor == 0) return false;
    }
    return true;
}

int nextPrime(int value) {
    while (!isPrime(value)) ++value;
    return value;
}

class DoubleHashTable {
private:
    enum class State { Empty, Occupied, Deleted };

    struct Entry {
        int key = 0;
        int value = 0;
        State state = State::Empty;
    };

    int capacity;
    vector<Entry> table;

    int normalizedModulo(int key, int mod) const {
        int result = key % mod;
        return result < 0 ? result + mod : result;
    }

    int hash1(int key) const {
        return normalizedModulo(key, capacity);
    }

    int hash2(int key) const {
        return 1 + normalizedModulo(key, capacity - 1);
    }

public:
    explicit DoubleHashTable(int requestedCapacity)
        : capacity(nextPrime(max(3, requestedCapacity))), table(capacity) {}

    bool insert(int key, int value) {
        int first = hash1(key);
        int step = hash2(key);
        int firstDeleted = -1;

        for (int i = 0; i < capacity; ++i) {
            int position = (first + 1LL * i * step) % capacity;
            Entry& entry = table[position];

            if (entry.state == State::Occupied && entry.key == key) {
                entry.value = value;
                return true;
            }

            if (entry.state == State::Deleted && firstDeleted == -1) {
                firstDeleted = position;
            }

            if (entry.state == State::Empty) {
                int destination = firstDeleted == -1 ? position : firstDeleted;
                table[destination].key = key;
                table[destination].value = value;
                table[destination].state = State::Occupied;
                return true;
            }
        }

        if (firstDeleted != -1) {
            table[firstDeleted].key = key;
            table[firstDeleted].value = value;
            table[firstDeleted].state = State::Occupied;
            return true;
        }

        return false;
    }

    bool find(int key, int& value) const {
        int first = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < capacity; ++i) {
            int position = (first + 1LL * i * step) % capacity;
            const Entry& entry = table[position];

            if (entry.state == State::Empty) return false;
            if (entry.state == State::Occupied && entry.key == key) {
                value = entry.value;
                return true;
            }
        }

        return false;
    }

    bool remove(int key) {
        int first = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < capacity; ++i) {
            int position = (first + 1LL * i * step) % capacity;
            Entry& entry = table[position];

            if (entry.state == State::Empty) return false;
            if (entry.state == State::Occupied && entry.key == key) {
                entry.state = State::Deleted;
                return true;
            }
        }

        return false;
    }

    int getCapacity() const {
        return capacity;
    }
};

template <typename Function>
long long measureAverage(Function function, int repetitions) {
    long long total = 0;
    for (int i = 0; i < repetitions; ++i) {
        auto start = steady_clock::now();
        function();
        auto finish = steady_clock::now();
        total += duration_cast<nanoseconds>(finish - start).count();
    }
    return total / repetitions;
}

void runBenchmark() {
    const vector<int> sizes = {1000, 10000, 100000};
    const int queryCount = 50000;
    mt19937 generator(2026);

    cout << "\n=== Сравнение двоичного поиска и хеш-таблицы ===\n";
    cout << "N | Двоичный поиск, нс | Двойное хеширование, нс\n";

    for (int size : sizes) {
        vector<int> values(size);
        iota(values.begin(), values.end(), 0);

        DoubleHashTable table(size * 2 + 1);
        for (int key = 0; key < size; ++key) {
            table.insert(key, key * 7 + 3);
        }

        uniform_int_distribution<int> distribution(0, size - 1);
        vector<int> queries(queryCount);
        for (int& query : queries) query = distribution(generator);

        volatile long long checksum = 0;
        long long binaryTime = measureAverage([&]() {
            long long local = 0;
            for (int query : queries) local += lastOccurrence(values, query);
            checksum = checksum + local;
        }, 5);

        long long hashTime = measureAverage([&]() {
            long long local = 0;
            int value = 0;
            for (int query : queries) {
                if (table.find(query, value)) local += value;
            }
            checksum = checksum + local;
        }, 5);

        cout << size << " | " << binaryTime << " | " << hashTime << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа №8. Двоичный поиск и хеш-таблицы\n";

    vector<int> sample = {1, 2, 2, 2, 3, 5, 5, 7, 9};
    cout << "Массив: ";
    for (int value : sample) cout << value << ' ';
    cout << "\nПоследнее вхождение 2: " << lastOccurrence(sample, 2) << '\n';
    cout << "Последнее вхождение 5: " << lastOccurrence(sample, 5) << '\n';
    cout << "Поиск 4: " << lastOccurrence(sample, 4) << '\n';

    DoubleHashTable table(17);
    table.insert(12, 120);
    table.insert(29, 290);
    table.insert(46, 460);

    int value = 0;
    cout << "\nПроверка хеш-таблицы с двойным хешированием:\n";
    if (table.find(29, value)) cout << "Ключ 29 найден, значение: " << value << '\n';
    cout << "Удаление ключа 29: " << (table.remove(29) ? "выполнено" : "не выполнено") << '\n';
    cout << "Поиск ключа 29 после удаления: "
         << (table.find(29, value) ? "найден" : "не найден") << '\n';
    table.insert(63, 630);
    cout << "Вставка ключа 63 после удаления: "
         << (table.find(63, value) ? "выполнена" : "не выполнена") << '\n';

    runBenchmark();
    return 0;
}
