#define NOMINMAX
#include <windows.h>

#include <iostream>
#include <memory>
#include <stdexcept>
#include <limits>
#include <utility>

using namespace std;

// Шаблонный динамический массив, реализованный без использования std::vector.
template <typename T>
class Vector {
private:
    T* data;
    int sz;
    int cap;

public:
    // Конструктор по умолчанию.
    Vector() noexcept : data(nullptr), sz(0), cap(0) {}

    // Конструктор копирования: создаёт независимую копию массива.
    Vector(const Vector& other) : data(nullptr), sz(other.sz), cap(other.cap) {
        if (cap > 0) {
            unique_ptr<T[]> newData(new T[cap]);

            for (int i = 0; i < sz; ++i) {
                newData[i] = other.data[i];
            }

            data = newData.release();
        }
    }

    // Конструктор перемещения: забирает память у другого объекта.
    Vector(Vector&& other) noexcept
        : data(other.data), sz(other.sz), cap(other.cap) {
        other.data = nullptr;
        other.sz = 0;
        other.cap = 0;
    }

    // Деструктор освобождает выделенную память.
    ~Vector() {
        delete[] data;
    }

    // Оператор присваивания копированием с защитой от самоприсваивания.
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector temp(other);
            swap(temp);
        }
        return *this;
    }

    // Оператор присваивания перемещением.
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data;

            data = other.data;
            sz = other.sz;
            cap = other.cap;

            other.data = nullptr;
            other.sz = 0;
            other.cap = 0;
        }
        return *this;
    }

    // Обмен содержимым двух векторов.
    void swap(Vector& other) noexcept {
        std::swap(data, other.data);
        std::swap(sz, other.sz);
        std::swap(cap, other.cap);
    }

    // Изменение ёмкости без изменения количества элементов.
    void reserve(int newCapacity) {
        if (newCapacity < 0) {
            throw invalid_argument("Ёмкость не может быть отрицательной");
        }

        if (newCapacity <= cap) {
            return;
        }

        // unique_ptr защищает новую память, если копирование завершится ошибкой.
        unique_ptr<T[]> newData(new T[newCapacity]);

        for (int i = 0; i < sz; ++i) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData.release();
        cap = newCapacity;
    }

    // Добавление элемента в конец массива.
    void push_back(const T& value) {
        if (sz == cap) {
            // Временная копия нужна на случай, если value ссылается на элемент этого же Vector.
            T valueCopy = value;

            int newCapacity = 1;
            if (cap > 0) {
                if (cap > numeric_limits<int>::max() / 2) {
                    throw length_error("Превышена максимальная ёмкость Vector");
                }
                newCapacity = cap * 2;
            }

            reserve(newCapacity);
            data[sz] = valueCopy;
        } else {
            data[sz] = value;
        }

        ++sz;
    }

    // Удаление последнего элемента.
    void pop_back() {
        if (sz == 0) {
            throw underflow_error("Нельзя удалить элемент: Vector пуст");
        }
        --sz;
    }

    // Возвращает количество элементов.
    int size() const noexcept {
        return sz;
    }

    // Возвращает выделенную ёмкость.
    int capacity() const noexcept {
        return cap;
    }

    // Проверка на пустоту.
    bool empty() const noexcept {
        return sz == 0;
    }

    // Доступ к элементу с проверкой границ.
    T& operator[](int index) {
        if (index < 0 || index >= sz) {
            throw out_of_range("Индекс находится вне границ Vector");
        }
        return data[index];
    }

    // Константный доступ к элементу с проверкой границ.
    const T& operator[](int index) const {
        if (index < 0 || index >= sz) {
            throw out_of_range("Индекс находится вне границ Vector");
        }
        return data[index];
    }

    // Возвращает минимальный элемент. Для пустого массива выбрасывает исключение.
    const T& min() const {
        if (sz == 0) {
            throw underflow_error("Нельзя найти минимум: Vector пуст");
        }

        int minIndex = 0;
        for (int i = 1; i < sz; ++i) {
            if (data[i] < data[minIndex]) {
                minIndex = i;
            }
        }
        return data[minIndex];
    }

    // Возвращает максимальный элемент. Для пустого массива выбрасывает исключение.
    const T& max() const {
        if (sz == 0) {
            throw underflow_error("Нельзя найти максимум: Vector пуст");
        }

        int maxIndex = 0;
        for (int i = 1; i < sz; ++i) {
            if (data[maxIndex] < data[i]) {
                maxIndex = i;
            }
        }
        return data[maxIndex];
    }
};

// Вывод элементов Vector через индексы, так как итераторы относятся к продвинутому уровню.
template <typename T>
void printVector(const Vector<T>& values) {
    cout << "[";
    for (int i = 0; i < values.size(); ++i) {
        cout << values[i];
        if (i + 1 < values.size()) {
            cout << ", ";
        }
    }
    cout << "]";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "=== Лабораторная работа №3: Vector<T> ===\n\n";

    // Проверка конструктора по умолчанию и добавления элементов.
    Vector<int> numbers;
    cout << "Начальный размер: " << numbers.size()
         << ", ёмкость: " << numbers.capacity() << "\n";

    cout << "\nДобавление элементов:\n";
    const int initialValues[] = {14, 3, 27, 9, 5};
    for (int value : initialValues) {
        numbers.push_back(value);
        cout << "push_back(" << value << "): size = " << numbers.size()
             << ", capacity = " << numbers.capacity() << "\n";
    }

    cout << "\nСодержимое Vector: ";
    printVector(numbers);
    cout << "\nМинимальный элемент: " << numbers.min() << "\n";
    cout << "Максимальный элемент: " << numbers.max() << "\n";

    // Демонстрация reserve: размер не меняется, увеличивается только ёмкость.
    cout << "\nВызов reserve(12):\n";
    numbers.reserve(12);
    cout << "Размер: " << numbers.size()
         << ", ёмкость: " << numbers.capacity() << "\n";

    // Демонстрация доступа по индексу и проверки выхода за границы.
    cout << "\nЭлемент с индексом 2: " << numbers[2] << "\n";
    try {
        cout << numbers[20] << "\n";
    } catch (const out_of_range& error) {
        cout << "Обработка ошибки индекса: " << error.what() << "\n";
    }

    // Демонстрация удаления последнего элемента.
    numbers.pop_back();
    cout << "\nПосле pop_back: ";
    printVector(numbers);
    cout << "\nРазмер: " << numbers.size() << "\n";

    // Демонстрация конструктора копирования и глубокого копирования.
    Vector<int> copied(numbers);
    copied[0] = 100;
    cout << "\nИсходный Vector после изменения копии: ";
    printVector(numbers);
    cout << "\nКопия после изменения первого элемента: ";
    printVector(copied);
    cout << "\n";

    // Демонстрация оператора присваивания копированием и самоприсваивания.
    Vector<int> assigned;
    assigned = numbers;
    assigned = assigned;
    cout << "\nРезультат копирующего присваивания и самоприсваивания: ";
    printVector(assigned);
    cout << "\n";

    // Демонстрация конструктора перемещения.
    Vector<int> moved(std::move(copied));
    cout << "\nОбъект после перемещения: ";
    printVector(moved);
    cout << "\nРазмер исходного объекта после перемещения: "
         << copied.size() << "\n";

    // Демонстрация оператора присваивания перемещением.
    Vector<int> moveAssigned;
    moveAssigned = std::move(assigned);
    cout << "\nРезультат перемещающего присваивания: ";
    printVector(moveAssigned);
    cout << "\nРазмер источника после перемещающего присваивания: "
         << assigned.size() << "\n";

    // Проверка работы шаблона с другим типом данных.
    Vector<double> decimalNumbers;
    decimalNumbers.push_back(4.5);
    decimalNumbers.push_back(1.2);
    decimalNumbers.push_back(8.7);
    cout << "\nПроверка Vector<double>: ";
    printVector(decimalNumbers);
    cout << "\nmin = " << decimalNumbers.min()
         << ", max = " << decimalNumbers.max() << "\n";

    // Проверка обработки удаления из пустого массива.
    Vector<int> emptyVector;
    try {
        emptyVector.pop_back();
    } catch (const underflow_error& error) {
        cout << "\nОбработка удаления из пустого Vector: " << error.what() << "\n";
    }

    // Проверка min() и max() для пустого массива.
    try {
        emptyVector.min();
    } catch (const underflow_error& error) {
        cout << "Обработка поиска минимума в пустом Vector: " << error.what() << "\n";
    }

    cout << "\n=== Демонстрация завершена ===\n";
    return 0;
}
