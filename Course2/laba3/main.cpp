#define NOMINMAX         
#include <windows.h>

#include <iostream> 
#include <stdexcept> 

using namespace std;

template <typename T>
class Vector {
private:
    T* data;
    int sz;
    int cap;
public:
    // Конструктор по умолчанию 
    Vector() : data(nullptr), sz(0), cap(0) {}
    // Конструктор размера 
    explicit Vector(int n) : sz(n), cap(n) {
        data = new T[cap];
        for (int i = 0; i < sz; i++) {
            data[i] = T();
        }
    }
    // Конструктор копирования 
    Vector(const Vector& other) : sz(other.sz), cap(other.cap) {
        data = new T[cap];
        for (int i = 0; i < sz; i++) {
            data[i] = other.data[i];
        }
    }

    // Конструктор перемещения 
    Vector(Vector&& other) noexcept
        : data(other.data), sz(other.sz), cap(other.cap) {
        other.data = nullptr;
        other.sz = 0;
        other.cap = 0;
    }

    // Деструктор 
    ~Vector() {
        delete[] data;
    }

    // Оператор присваивания копированием 
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector temp(other);
            swap(temp);
        }
        return *this;
    }

    // Оператор присваивания перемещением 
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

    // Доступ по индексу 
    T& operator[](int index) {
        if (index < 0 || index >= sz) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= sz) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    // Методы доступа 
    int size() const { return sz; }
    int capacity() const { return cap; }
    bool empty() const { return sz == 0; }

    // Резервирование памяти 
    void reserve(int newCap) {
        if (newCap <= cap) return;

        T* newData = new T[newCap];
        for (int i = 0; i < sz; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        cap = newCap;
    }

    // Добавление в конец 
    void push_back(const T& value) {
        if (sz >= cap) {
            int newCap = (cap == 0) ? 1 : cap * 2;
            reserve(newCap);
        }
        data[sz++] = value;
    }

    // Удаление последнего элемента 
    void pop_back() {
        if (empty()) {
            throw std::underflow_error("Vector is empty");
        }
        sz--;
    }

    // Изменение размера 
    void resize(int newSize, const T& defaultValue = T()) {
        if (newSize < sz) {
            sz = newSize;
        }
        else if (newSize > sz) {
            if (newSize > cap) {
                reserve(newSize);
            }
            for (int i = sz; i < newSize; i++) {
                data[i] = defaultValue;
            }
            sz = newSize;
        }
    }

    // Очистка 
    void clear() {
        sz = 0;
    }

    // Обмен содержимого 
    void swap(Vector& other) {
        std::swap(data, other.data);
        std::swap(sz, other.sz);
        std::swap(cap, other.cap);
    }


    //Методы для среднего уровня мин и макс элементы
    // 
    // Минимальный элемент
    T min() const {
        if (empty()) {
            throw std::underflow_error("Vector is empty");
        }
        T minVal = data[0];
        for (int i = 1; i < sz; i++) {
            if (data[i] < minVal) {
                minVal = data[i];
            }
        }
        return minVal;
    }
    // Максимальный элемент
    T max() const {
        if (empty()) {
            throw std::underflow_error("Vector is empty");
        }
        T maxVal = data[0];
        for (int i = 1; i < sz; i++) {
            if (data[i] > maxVal) {
                maxVal = data[i];
            }
        }
        return maxVal;
    }

    // Итераторы 
    T* begin() { return data; }
    T* end() { return data + sz; }
    const T* begin() const { return data; }
    const T* end() const { return data + sz; }
};

// Демонстрация работы 
int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    Vector<int> v;

    cout << "=== Демонстрация Vector ===" << endl;
    cout << "Начальный размер: " << v.size() << ", ёмкость: " << v.capacity()
        << endl;

    for (int i = 1; i <= 10; i++) {
        v.push_back(i);
        cout << "push_back(" << i << "): размер=" << v.size()
            << ", ёмкость=" << v.capacity() << endl;
    }

    cout << "\nСодержимое через range-based for: ";
    for (int x : v) {
        cout << x << " ";
    }
    cout << endl;

    cout << "\nДоступ по индексу: v[5] = " << v[5] << endl;

    v.pop_back();
    cout << "\nПосле pop_back: размер=" << v.size() << endl;

    v.resize(15, 0);
    cout << "После resize(15, 0): размер=" << v.size() << endl;
    cout << "Максимальный элемент= " << v.max() << endl;
    cout << "Минимальный элемент= " << v.min() << endl;
    return 0;
}