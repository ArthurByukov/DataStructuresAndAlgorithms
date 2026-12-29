#include <iostream>
#include <stdexcept> 
template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int count;
public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~SinglyLinkedList() { clear(); }
    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        if (tail == nullptr) tail = newNode;
        count++;

    }

    T get_max() const {
        if (head == nullptr) {
            throw std::underflow_error("List is empty");
        }

        T maxValue = head->data;
        Node* current = head->next;

        while (current != nullptr) {
            if (current->data > maxValue) {
                maxValue = current->data;
            }
            current = current->next;
        }

        return maxValue;
    }
    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    void pop_front() {
        if (head == nullptr) throw std::underflow_error("List is empty");
        Node* temp = head;
        head = head->next;
        delete temp;
        count--;
        if (head == nullptr) tail = nullptr;
    }

    void print() const {
        Node* current = head;
        std::cout << "[";
        while (current != nullptr) {
            std::cout << current->data;
            if (current->next != nullptr) std::cout << ", ";
            current = current->next;
        }
        std::cout << "]" << std::endl;
    }

    int size() const { return count; }
    bool empty() const { return head == nullptr; }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }
};

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~DoublyLinkedList() { clear(); }

    T getMiddle() const {
        if (head == nullptr) {
            throw std::underflow_error("List is empty");
        }

        Node* slow = head;
        Node* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        return slow->data;
    }
    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (tail == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    void pop_back() {
        if (tail == nullptr) throw std::underflow_error("List is empty");
        Node* temp = tail;
        tail = tail->prev;
        if (tail != nullptr) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        count--;
    }

    void print() const {
        Node* current = head;
        std::cout << "[";
        while (current != nullptr) {
            std::cout << current->data;
            if (current->next != nullptr) std::cout << ", ";
            current = current->next;
        }
        std::cout << "]" << std::endl;
    }

    void printReverse() const {
        Node* current = tail;
        std::cout << "[";
        while (current != nullptr) {
            std::cout << current->data;
            if (current->prev != nullptr) std::cout << ", ";
            current = current->prev;
        }
        std::cout << "]" << std::endl;
    }

    int size() const { return count; }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }
};


int main() {
    setlocale(LC_ALL, "ru");
    SinglyLinkedList<int> list;
    std::cout << "=== Односвязный список ===" << std::endl;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_front(5);
    std::cout << "Список: ";
    list.print();
    std::cout << "Размер: " << list.size() << std::endl;
    list.pop_front();
    std::cout << "После pop_front: ";
    list.print();
    std::cout << "Максимальный элемент: " << list.get_max() << std::endl;



    DoublyLinkedList<int> listD;

    for (int i = 1; i <= 5; i++) {
        listD.push_back(i * 10);
    }

    std::cout << "=== Двусвязный список ===" << std::endl;
    std::cout << "Прямой порядок: ";
    listD.print();
    std::cout << "Обратный порядок: ";
    listD.printReverse();
    listD.pop_back();
    std::cout << "После pop_back: ";
    listD.print();
    std::cout << "Средний элемент: " << listD.getMiddle();
    return 0;
}