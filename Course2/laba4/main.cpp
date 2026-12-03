#define NOMINMAX
#include <windows.h>

#include <iostream>
#include <stdexcept>
#include <cstddef>

using namespace std;

// Односвязный список.
template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;

        explicit Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;
    size_t count;

public:
    // Создаёт пустой список.
    SinglyLinkedList() : head(nullptr), count(0) {}

    // Копирование отключено, чтобы избежать поверхностного копирования указателей.
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // Освобождает все узлы списка.
    ~SinglyLinkedList() {
        clear();
    }

    // Добавляет элемент в начало списка. O(1).
    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        ++count;
    }

    // Удаляет первый элемент списка. O(1).
    void pop_front() {
        if (head == nullptr) {
            throw underflow_error("Нельзя удалить элемент: односвязный список пуст");
        }

        Node* nodeToDelete = head;
        head = head->next;
        delete nodeToDelete;
        --count;
    }

    // Проверяет, содержится ли значение в списке. O(n).
    bool find(const T& value) const {
        Node* current = head;

        while (current != nullptr) {
            if (current->data == value) {
                return true;
            }
            current = current->next;
        }

        return false;
    }

    // Возвращает минимальный элемент. Для пустого списка выбрасывает исключение.
    const T& min() const {
        if (head == nullptr) {
            throw underflow_error("Нельзя найти минимум: односвязный список пуст");
        }

        Node* minNode = head;
        Node* current = head->next;

        while (current != nullptr) {
            if (current->data < minNode->data) {
                minNode = current;
            }
            current = current->next;
        }

        return minNode->data;
    }

    // Выводит элементы списка от головы к концу. O(n).
    void print() const {
        Node* current = head;
        cout << "[";

        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << ", ";
            }
            current = current->next;
        }

        cout << "]" << endl;
    }

    // Удаляет все узлы списка. O(n).
    void clear() {
        while (head != nullptr) {
            Node* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
        }

        count = 0;
    }

    // Возвращает количество элементов. O(1).
    size_t size() const {
        return count;
    }

    // Проверяет, пуст ли список. O(1).
    bool empty() const {
        return head == nullptr;
    }
};

// Двусвязный список.
template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        explicit Node(const T& value)
            : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t count;

public:
    // Создаёт пустой список.
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    // Копирование отключено, чтобы избежать поверхностного копирования указателей.
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Освобождает все узлы списка.
    ~DoublyLinkedList() {
        clear();
    }

    // Добавляет элемент в начало списка. O(1).
    void push_front(const T& value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }

        ++count;
    }

    // Добавляет элемент в конец списка. O(1).
    void push_back(const T& value) {
        Node* newNode = new Node(value);

        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        ++count;
    }

    // Удаляет первый элемент списка. O(1).
    void pop_front() {
        if (head == nullptr) {
            throw underflow_error("Нельзя удалить элемент: двусвязный список пуст");
        }

        Node* nodeToDelete = head;
        head = head->next;

        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }

        delete nodeToDelete;
        --count;
    }

    // Удаляет последний элемент списка. O(1).
    void pop_back() {
        if (tail == nullptr) {
            throw underflow_error("Нельзя удалить элемент: двусвязный список пуст");
        }

        Node* nodeToDelete = tail;
        tail = tail->prev;

        if (tail != nullptr) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }

        delete nodeToDelete;
        --count;
    }

    // Проверяет, содержится ли значение в списке. O(n).
    bool find(const T& value) const {
        Node* current = head;

        while (current != nullptr) {
            if (current->data == value) {
                return true;
            }
            current = current->next;
        }

        return false;
    }

    // Возвращает средний элемент без использования счётчика размера.
    // Для чётного количества элементов возвращается первый из двух центральных.
    // Время O(n), дополнительная память O(1).
    const T& getMiddle() const {
        if (head == nullptr) {
            throw underflow_error("Нельзя найти средний элемент: двусвязный список пуст");
        }

        Node* slow = head;
        Node* fast = head;

        // Быстрый указатель проходит по два узла, медленный — по одному.
        // В результате slow останавливается на среднем элементе.
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        return slow->data;
    }

    // Выводит элементы от головы к хвосту. O(n).
    void print() const {
        Node* current = head;
        cout << "[";

        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << ", ";
            }
            current = current->next;
        }

        cout << "]" << endl;
    }

    // Выводит элементы от хвоста к голове. O(n).
    void printReverse() const {
        Node* current = tail;
        cout << "[";

        while (current != nullptr) {
            cout << current->data;
            if (current->prev != nullptr) {
                cout << ", ";
            }
            current = current->prev;
        }

        cout << "]" << endl;
    }

    // Удаляет все узлы списка. O(n).
    void clear() {
        while (head != nullptr) {
            Node* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
        }

        tail = nullptr;
        count = 0;
    }

    // Возвращает количество элементов. O(1).
    size_t size() const {
        return count;
    }

    // Проверяет, пуст ли список. O(1).
    bool empty() const {
        return head == nullptr;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "=== Лабораторная работа №4: связные списки ===\n\n";

    // Демонстрация односвязного списка.
    cout << "=== Односвязный список ===" << endl;

    SinglyLinkedList<int> singlyList;
    singlyList.push_front(40);
    singlyList.push_front(30);
    singlyList.push_front(10);
    singlyList.push_front(20);

    cout << "Список после добавления элементов: ";
    singlyList.print();
    cout << "Размер: " << singlyList.size() << endl;
    cout << "Поиск значения 30: "
         << (singlyList.find(30) ? "найдено" : "не найдено") << endl;
    cout << "Поиск значения 99: "
         << (singlyList.find(99) ? "найдено" : "не найдено") << endl;
    cout << "Минимальный элемент: " << singlyList.min() << endl;

    singlyList.pop_front();
    cout << "После pop_front: ";
    singlyList.print();
    cout << "Размер после удаления: " << singlyList.size() << endl;

    // Демонстрация двусвязного списка.
    cout << "\n=== Двусвязный список ===" << endl;

    DoublyLinkedList<int> doublyList;
    doublyList.push_back(10);
    doublyList.push_back(20);
    doublyList.push_back(30);
    doublyList.push_back(40);
    doublyList.push_back(50);

    cout << "Список в прямом порядке: ";
    doublyList.print();
    cout << "Список в обратном порядке: ";
    doublyList.printReverse();
    cout << "Средний элемент (5 элементов): " << doublyList.getMiddle() << endl;

    // Проверка getMiddle для чётного количества элементов.
    doublyList.push_back(60);
    cout << "После добавления 60: ";
    doublyList.print();
    cout << "Средний элемент (6 элементов, левый центральный): "
         << doublyList.getMiddle() << endl;

    // Проверка корректного обновления head и tail после удаления.
    doublyList.pop_front();
    doublyList.pop_back();
    cout << "После pop_front и pop_back: ";
    doublyList.print();

    doublyList.push_back(70);
    cout << "После повторного добавления в конец: ";
    doublyList.print();
    cout << "Поиск значения 40: "
         << (doublyList.find(40) ? "найдено" : "не найдено") << endl;
    cout << "Размер: " << doublyList.size() << endl;

    // Проверка обработки операций над пустыми списками.
    cout << "\n=== Проверка пустых списков ===" << endl;

    SinglyLinkedList<int> emptySinglyList;
    try {
        emptySinglyList.pop_front();
    } catch (const underflow_error& error) {
        cout << "Односвязный список: " << error.what() << endl;
    }

    try {
        emptySinglyList.min();
    } catch (const underflow_error& error) {
        cout << "Поиск минимума: " << error.what() << endl;
    }

    DoublyLinkedList<int> emptyDoublyList;
    try {
        emptyDoublyList.getMiddle();
    } catch (const underflow_error& error) {
        cout << "Поиск среднего элемента: " << error.what() << endl;
    }

    cout << "\n=== Демонстрация завершена ===" << endl;
    return 0;
}
