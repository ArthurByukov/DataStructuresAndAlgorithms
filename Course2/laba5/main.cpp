#define NOMINMAX
#pragma execution_character_set("utf-8")
#include <windows.h>

#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <limits>
#include <functional>
#include <utility>

using namespace std;

// Стек с получением минимального элемента за O(1).
template <typename T>
class MinStack {
private:
    T* data;
    T* minData;
    size_t count;
    size_t capacity;

    void reserve(size_t newCapacity) {
        if (newCapacity <= capacity) {
            return;
        }

        T* newData = new T[newCapacity];
        T* newMinData = nullptr;

        try {
            newMinData = new T[newCapacity];

            for (size_t i = 0; i < count; ++i) {
                newData[i] = data[i];
                newMinData[i] = minData[i];
            }
        } catch (...) {
            delete[] newData;
            delete[] newMinData;
            throw;
        }

        delete[] data;
        delete[] minData;
        data = newData;
        minData = newMinData;
        capacity = newCapacity;
    }

    void ensureCapacity() {
        if (count < capacity) {
            return;
        }

        if (capacity > numeric_limits<size_t>::max() / 2) {
            throw length_error("Слишком большой стек");
        }

        reserve(capacity == 0 ? 4 : capacity * 2);
    }

public:
    explicit MinStack(size_t initialCapacity = 4)
        : data(nullptr), minData(nullptr), count(0), capacity(0) {
        if (initialCapacity == 0) {
            initialCapacity = 1;
        }
        reserve(initialCapacity);
    }

    MinStack(const MinStack&) = delete;
    MinStack& operator=(const MinStack&) = delete;

    ~MinStack() {
        delete[] data;
        delete[] minData;
    }

    // Добавляет элемент. Амортизированная сложность O(1).
    void push(const T& value) {
        ensureCapacity();

        data[count] = value;
        if (count == 0 || value < minData[count - 1]) {
            minData[count] = value;
        } else {
            minData[count] = minData[count - 1];
        }
        ++count;
    }

    // Удаляет и возвращает верхний элемент. O(1).
    T pop() {
        if (isEmpty()) {
            throw underflow_error("Нельзя выполнить pop: стек пуст");
        }

        T value = data[count - 1];
        --count;
        return value;
    }

    // Возвращает верхний элемент без удаления. O(1).
    const T& top() const {
        if (isEmpty()) {
            throw underflow_error("Нельзя выполнить top: стек пуст");
        }
        return data[count - 1];
    }

    // Возвращает минимальный элемент. O(1).
    const T& getMin() const {
        if (isEmpty()) {
            throw underflow_error("Нельзя найти минимум: стек пуст");
        }
        return minData[count - 1];
    }

    bool isEmpty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }

    void print() const {
        cout << "[";
        for (size_t i = 0; i < count; ++i) {
            cout << data[i];
            if (i + 1 < count) {
                cout << ", ";
            }
        }
        cout << "]" << endl;
    }
};

// Вспомогательный динамический дек на кольцевом массиве.
// Используется очередью для хранения элементов и кандидатов на минимум.
template <typename T>
class RingDeque {
private:
    T* data;
    size_t headIndex;
    size_t count;
    size_t capacity;

    void ensureCapacity() {
        if (count < capacity) {
            return;
        }

        if (capacity > numeric_limits<size_t>::max() / 2) {
            throw length_error("Слишком большой кольцевой буфер");
        }

        reserve(capacity == 0 ? 4 : capacity * 2);
    }

public:
    explicit RingDeque(size_t initialCapacity = 8)
        : data(nullptr), headIndex(0), count(0), capacity(initialCapacity) {
        if (capacity == 0) {
            capacity = 1;
        }
        data = new T[capacity];
    }

    RingDeque(const RingDeque&) = delete;
    RingDeque& operator=(const RingDeque&) = delete;

    ~RingDeque() {
        delete[] data;
    }

    // Гарантирует место для следующего добавления в конец.
    void prepareForPushBack() {
        ensureCapacity();
    }

    void reserve(size_t newCapacity) {
        if (newCapacity <= capacity) {
            return;
        }

        T* newData = new T[newCapacity];
        try {
            for (size_t i = 0; i < count; ++i) {
                newData[i] = data[(headIndex + i) % capacity];
            }
        } catch (...) {
            delete[] newData;
            throw;
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
        headIndex = 0;
    }

    void push_back(const T& value) {
        ensureCapacity();
        data[(headIndex + count) % capacity] = value;
        ++count;
    }

    void push_front(const T& value) {
        ensureCapacity();
        const size_t newHead = (headIndex + capacity - 1) % capacity;
        data[newHead] = value;
        headIndex = newHead;
        ++count;
    }

    T pop_front() {
        if (isEmpty()) {
            throw underflow_error("Кольцевой буфер пуст");
        }

        T value = data[headIndex];
        headIndex = (headIndex + 1) % capacity;
        --count;
        if (count == 0) {
            headIndex = 0;
        }
        return value;
    }

    T pop_back() {
        if (isEmpty()) {
            throw underflow_error("Кольцевой буфер пуст");
        }

        const size_t lastIndex = (headIndex + count - 1) % capacity;
        T value = data[lastIndex];
        --count;
        if (count == 0) {
            headIndex = 0;
        }
        return value;
    }

    T& front() {
        if (isEmpty()) {
            throw underflow_error("Кольцевой буфер пуст");
        }
        return data[headIndex];
    }

    const T& front() const {
        if (isEmpty()) {
            throw underflow_error("Кольцевой буфер пуст");
        }
        return data[headIndex];
    }

    T& back() {
        if (isEmpty()) {
            throw underflow_error("Кольцевой буфер пуст");
        }
        return data[(headIndex + count - 1) % capacity];
    }

    const T& back() const {
        if (isEmpty()) {
            throw underflow_error("Кольцевой буфер пуст");
        }
        return data[(headIndex + count - 1) % capacity];
    }

    bool isEmpty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }
};

// Элемент очереди хранит значение и уникальный номер для обработки дубликатов.
template <typename T>
struct QueueEntry {
    T value;
    size_t id;

    QueueEntry() : value(), id(0) {}
    QueueEntry(const T& item, size_t identifier) : value(item), id(identifier) {}
};

// Очередь с получением минимума за O(1).
template <typename T>
class MinQueue {
private:
    RingDeque<QueueEntry<T> > elements;
    RingDeque<QueueEntry<T> > minimumCandidates;
    size_t nextId;

public:
    MinQueue() : elements(8), minimumCandidates(8), nextId(0) {}

    MinQueue(const MinQueue&) = delete;
    MinQueue& operator=(const MinQueue&) = delete;

    // Добавляет элемент в конец. Амортизированная сложность O(1).
    void enqueue(const T& value) {
        if (nextId == numeric_limits<size_t>::max()) {
            throw length_error("Исчерпаны идентификаторы элементов очереди");
        }

        // Резервируем место заранее, чтобы не менять очередь при нехватке памяти.
        elements.prepareForPushBack();
        minimumCandidates.prepareForPushBack();

        QueueEntry<T> entry(value, nextId);
        elements.push_back(entry);

        // Удаляем кандидатов, которые заведомо больше нового элемента.
        while (!minimumCandidates.isEmpty() &&
               minimumCandidates.back().value > value) {
            minimumCandidates.pop_back();
        }

        minimumCandidates.push_back(entry);
        ++nextId;
    }

    // Удаляет и возвращает первый элемент. Амортизированная сложность O(1).
    T dequeue() {
        if (isEmpty()) {
            throw underflow_error("Нельзя выполнить dequeue: очередь пуста");
        }

        QueueEntry<T> removed = elements.pop_front();
        if (!minimumCandidates.isEmpty() &&
            minimumCandidates.front().id == removed.id) {
            minimumCandidates.pop_front();
        }
        return removed.value;
    }

    // Возвращает первый элемент без удаления. O(1).
    const T& front() const {
        if (isEmpty()) {
            throw underflow_error("Нельзя выполнить front: очередь пуста");
        }
        return elements.front().value;
    }

    // Возвращает минимальный элемент. O(1).
    const T& getMin() const {
        if (isEmpty()) {
            throw underflow_error("Нельзя найти минимум: очередь пуста");
        }
        return minimumCandidates.front().value;
    }

    bool isEmpty() const {
        return elements.isEmpty();
    }

    size_t size() const {
        return elements.size();
    }


};

// Дек с получением минимума за O(1).
// Узлы хранятся в двусвязном списке, а указатели на них - в индексируемой min-куче.
template <typename T>
class MinDeque {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        size_t heapIndex;

        explicit Node(const T& value)
            : data(value), prev(nullptr), next(nullptr), heapIndex(0) {}
    };

    Node* head;
    Node* tail;
    Node** heap;
    size_t count;
    size_t heapSize;
    size_t heapCapacity;

    void ensureHeapCapacity() {
        if (heapSize < heapCapacity) {
            return;
        }

        if (heapCapacity > numeric_limits<size_t>::max() / 2) {
            throw length_error("Слишком большой дек");
        }

        const size_t newCapacity = heapCapacity == 0 ? 4 : heapCapacity * 2;
        Node** newHeap = new Node*[newCapacity];
        for (size_t i = 0; i < heapSize; ++i) {
            newHeap[i] = heap[i];
        }

        delete[] heap;
        heap = newHeap;
        heapCapacity = newCapacity;
    }

    void swapHeapNodes(size_t first, size_t second) {
        Node* temp = heap[first];
        heap[first] = heap[second];
        heap[second] = temp;
        heap[first]->heapIndex = first;
        heap[second]->heapIndex = second;
    }

    void siftUp(size_t index) {
        while (index > 0) {
            const size_t parent = (index - 1) / 2;
            if (!(heap[index]->data < heap[parent]->data)) {
                break;
            }
            swapHeapNodes(index, parent);
            index = parent;
        }
    }

    void siftDown(size_t index) {
        while (true) {
            const size_t left = index * 2 + 1;
            const size_t right = index * 2 + 2;
            size_t smallest = index;

            if (left < heapSize && heap[left]->data < heap[smallest]->data) {
                smallest = left;
            }
            if (right < heapSize && heap[right]->data < heap[smallest]->data) {
                smallest = right;
            }
            if (smallest == index) {
                break;
            }

            swapHeapNodes(index, smallest);
            index = smallest;
        }
    }

    void insertIntoHeap(Node* node) {
        ensureHeapCapacity();
        heap[heapSize] = node;
        node->heapIndex = heapSize;
        ++heapSize;
        siftUp(node->heapIndex);
    }

    void removeFromHeap(Node* node) {
        const size_t index = node->heapIndex;
        const size_t lastIndex = heapSize - 1;

        if (index != lastIndex) {
            heap[index] = heap[lastIndex];
            heap[index]->heapIndex = index;
        }

        --heapSize;
        node->heapIndex = numeric_limits<size_t>::max();

        if (index < heapSize) {
            if (index > 0 && heap[index]->data < heap[(index - 1) / 2]->data) {
                siftUp(index);
            } else {
                siftDown(index);
            }
        }
    }

    void addNode(Node* node, bool atFront) {
        try {
            insertIntoHeap(node);
        } catch (...) {
            delete node;
            throw;
        }

        if (head == nullptr) {
            head = tail = node;
        } else if (atFront) {
            node->next = head;
            head->prev = node;
            head = node;
        } else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        ++count;
    }

public:
    MinDeque()
        : head(nullptr), tail(nullptr), heap(nullptr), count(0),
          heapSize(0), heapCapacity(0) {}

    MinDeque(const MinDeque&) = delete;
    MinDeque& operator=(const MinDeque&) = delete;

    ~MinDeque() {
        clear();
        delete[] heap;
    }

    // Добавляет элемент в начало. O(log n) из-за обновления кучи.
    void push_front(const T& value) {
        addNode(new Node(value), true);
    }

    // Добавляет элемент в конец. O(log n) из-за обновления кучи.
    void push_back(const T& value) {
        addNode(new Node(value), false);
    }

    // Удаляет и возвращает первый элемент. O(log n).
    T pop_front() {
        if (head == nullptr) {
            throw underflow_error("Нельзя выполнить pop_front: дек пуст");
        }

        Node* node = head;
        T value = node->data;
        removeFromHeap(node);

        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }

        delete node;
        --count;
        return value;
    }

    // Удаляет и возвращает последний элемент. O(log n).
    T pop_back() {
        if (tail == nullptr) {
            throw underflow_error("Нельзя выполнить pop_back: дек пуст");
        }

        Node* node = tail;
        T value = node->data;
        removeFromHeap(node);

        tail = tail->prev;
        if (tail != nullptr) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }

        delete node;
        --count;
        return value;
    }

    // Возвращает первый элемент. O(1).
    const T& front() const {
        if (head == nullptr) {
            throw underflow_error("Дек пуст");
        }
        return head->data;
    }

    // Возвращает последний элемент. O(1).
    const T& back() const {
        if (tail == nullptr) {
            throw underflow_error("Дек пуст");
        }
        return tail->data;
    }

    // Возвращает минимальный элемент. O(1).
    const T& getMin() const {
        if (heapSize == 0) {
            throw underflow_error("Нельзя найти минимум: дек пуст");
        }
        return heap[0]->data;
    }

    bool isEmpty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }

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

    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
        count = 0;
        heapSize = 0;
    }
};

// Собственная реализация приоритетной очереди на двоичной куче.
// По умолчанию используется max-heap; компаратор позволяет создать min-heap.
template <typename T, typename Compare = less<T> >
class PriorityQueue {
private:
    T* heap;
    size_t count;
    size_t capacity;
    Compare compare;

    void ensureCapacity() {
        if (count < capacity) {
            return;
        }

        if (capacity > numeric_limits<size_t>::max() / 2) {
            throw length_error("Слишком большая приоритетная очередь");
        }

        const size_t newCapacity = capacity == 0 ? 4 : capacity * 2;
        T* newHeap = new T[newCapacity];
        try {
            for (size_t i = 0; i < count; ++i) {
                newHeap[i] = heap[i];
            }
        } catch (...) {
            delete[] newHeap;
            throw;
        }

        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }

    void siftUp(size_t index) {
        while (index > 0) {
            const size_t parent = (index - 1) / 2;
            if (!compare(heap[parent], heap[index])) {
                break;
            }
            swap(heap[parent], heap[index]);
            index = parent;
        }
    }

    void siftDown(size_t index) {
        while (true) {
            const size_t left = index * 2 + 1;
            const size_t right = index * 2 + 2;
            size_t best = index;

            if (left < count && compare(heap[best], heap[left])) {
                best = left;
            }
            if (right < count && compare(heap[best], heap[right])) {
                best = right;
            }
            if (best == index) {
                break;
            }

            swap(heap[index], heap[best]);
            index = best;
        }
    }

public:
    explicit PriorityQueue(size_t initialCapacity = 8,
                           const Compare& comp = Compare())
        : heap(nullptr), count(0), capacity(initialCapacity), compare(comp) {
        if (capacity == 0) {
            capacity = 1;
        }
        heap = new T[capacity];
    }

    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    ~PriorityQueue() {
        delete[] heap;
    }

    // Добавляет элемент в кучу. O(log n).
    void push(const T& value) {
        ensureCapacity();
        heap[count] = value;
        ++count;
        siftUp(count - 1);
    }

    // Удаляет и возвращает элемент с наивысшим приоритетом. O(log n).
    T pop() {
        if (isEmpty()) {
            throw underflow_error("Нельзя выполнить pop: приоритетная очередь пуста");
        }

        T result = heap[0];
        --count;
        if (count > 0) {
            heap[0] = heap[count];
            siftDown(0);
        }
        return result;
    }

    // Возвращает элемент с наивысшим приоритетом без удаления. O(1).
    const T& top() const {
        if (isEmpty()) {
            throw underflow_error("Нельзя выполнить top: приоритетная очередь пуста");
        }
        return heap[0];
    }

    bool isEmpty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }
};

// Описание одного отсортированного массива для задачи слияния K списков.
struct SortedListView {
    const int* values;
    size_t size;
};

// Элемент кучи хранит значение и позицию, откуда оно было взято.
struct HeapEntry {
    int value;
    size_t listIndex;
    size_t elementIndex;

    HeapEntry() : value(0), listIndex(0), elementIndex(0) {}
    HeapEntry(int v, size_t list, size_t index)
        : value(v), listIndex(list), elementIndex(index) {}
};

// Компаратор задаёт min-heap: меньшее значение имеет больший приоритет.
struct HeapEntryCompare {
    bool operator()(const HeapEntry& left, const HeapEntry& right) const {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        if (left.listIndex != right.listIndex) {
            return left.listIndex > right.listIndex;
        }
        return left.elementIndex > right.elementIndex;
    }
};

// Объединяет K отсортированных списков в один отсортированный массив.
// Входные списки не изменяются; вызывающий код освобождает результат через delete[].
int* mergeKSortedLists(const SortedListView lists[], size_t k, size_t& resultSize) {
    resultSize = 0;
    size_t totalSize = 0;

    // Проверяем входные данные и суммарный размер результата.
    for (size_t i = 0; i < k; ++i) {
        if (lists[i].size > 0 && lists[i].values == nullptr) {
            throw invalid_argument("У непустого списка отсутствует массив данных");
        }

        for (size_t j = 1; j < lists[i].size; ++j) {
            if (lists[i].values[j] < lists[i].values[j - 1]) {
                throw invalid_argument("Все входные списки должны быть отсортированы");
            }
        }

        if (lists[i].size > numeric_limits<size_t>::max() - totalSize) {
            throw length_error("Слишком большой результат слияния");
        }
        totalSize += lists[i].size;
    }

    if (totalSize == 0) {
        return nullptr;
    }

    int* result = new int[totalSize];

    try {
        PriorityQueue<HeapEntry, HeapEntryCompare> minHeap(k == 0 ? 1 : k);

        // В кучу помещается первый элемент каждого непустого списка.
        for (size_t i = 0; i < k; ++i) {
            if (lists[i].size > 0) {
                minHeap.push(HeapEntry(lists[i].values[0], i, 0));
            }
        }

        // Каждый раз извлекается наименьший текущий элемент.
        while (!minHeap.isEmpty()) {
            HeapEntry smallest = minHeap.pop();
            result[resultSize++] = smallest.value;

            const size_t nextIndex = smallest.elementIndex + 1;
            if (nextIndex < lists[smallest.listIndex].size) {
                minHeap.push(HeapEntry(
                    lists[smallest.listIndex].values[nextIndex],
                    smallest.listIndex,
                    nextIndex
                ));
            }
        }
    } catch (...) {
        delete[] result;
        throw;
    }

    return result;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "==================================================" << endl;
    cout << "ЛАБОРАТОРНАЯ РАБОТА №5. ВАРИАНТ 4" << endl;
    cout << "Стек, очередь, дек и приоритетная очередь" << endl;
    cout << "==================================================" << endl;

    // Задание 1. Минимальный элемент в стеке за O(1).
    cout << "\n1. СТЕК С ПОЛУЧЕНИЕМ МИНИМУМА ЗА O(1)" << endl;
    MinStack<int> stack;
    stack.push(8);
    stack.push(3);
    stack.push(6);
    stack.push(1);
    cout << "Стек: ";
    stack.print();
    cout << "Верхний элемент: " << stack.top() << endl;
    cout << "Минимальный элемент: " << stack.getMin() << endl;
    cout << "Удалённый элемент: " << stack.pop() << endl;
    cout << "Стек после pop: ";
    stack.print();
    cout << "Новый минимум: " << stack.getMin() << endl;

    // Задание 2. Минимальный элемент в очереди за O(1).
    cout << "\n2. ОЧЕРЕДЬ С ПОЛУЧЕНИЕМ МИНИМУМА ЗА O(1)" << endl;
    MinQueue<int> queue;
    queue.enqueue(8);
    queue.enqueue(3);
    queue.enqueue(6);
    queue.enqueue(1);
    cout << "Размер очереди: " << queue.size() << endl;
    cout << "Первый элемент: " << queue.front() << endl;
    cout << "Минимальный элемент: " << queue.getMin() << endl;
    cout << "Извлечённый элемент: " << queue.dequeue() << endl;
    cout << "Первый элемент после dequeue: " << queue.front() << endl;
    cout << "Минимум после dequeue: " << queue.getMin() << endl;

    // Проверяем корректную работу с повторяющимися минимумами.
    queue.enqueue(3);
    queue.enqueue(2);
    cout << "После добавления 3 и 2 минимум: " << queue.getMin() << endl;
    while (!queue.isEmpty()) {
        cout << queue.dequeue();
        if (!queue.isEmpty()) {
            cout << " ";
        }
    }
    cout << "\nОчередь пуста: " << (queue.isEmpty() ? "да" : "нет") << endl;

    // Задание 3. Минимальный элемент в деке за O(1).
    cout << "\n3. ДЕК С ПОЛУЧЕНИЕМ МИНИМУМА ЗА O(1)" << endl;
    MinDeque<int> deque;
    deque.push_back(8);
    deque.push_front(3);
    deque.push_back(6);
    deque.push_front(1);
    cout << "Дек: ";
    deque.print();
    cout << "Первый элемент: " << deque.front() << endl;
    cout << "Последний элемент: " << deque.back() << endl;
    cout << "Минимальный элемент: " << deque.getMin() << endl;
    cout << "Удалён первый элемент: " << deque.pop_front() << endl;
    cout << "Дек после pop_front: ";
    deque.print();
    cout << "Минимум после удаления: " << deque.getMin() << endl;
    cout << "Удалён последний элемент: " << deque.pop_back() << endl;
    cout << "Дек после pop_back: ";
    deque.print();
    cout << "Минимум: " << deque.getMin() << endl;

    // Задание 4. Слияние K отсортированных списков при помощи min-heap.
    cout << "\n4. СЛИЯНИЕ K ОТСОРТИРОВАННЫХ СПИСКОВ" << endl;
    const int firstList[] = {1, 4, 7, 10};
    const int secondList[] = {2, 5, 8, 11};
    const int thirdList[] = {3, 6, 9, 12};
    const int fourthList[] = {0, 13, 14};

    const SortedListView lists[] = {
        {firstList, sizeof(firstList) / sizeof(firstList[0])},
        {secondList, sizeof(secondList) / sizeof(secondList[0])},
        {thirdList, sizeof(thirdList) / sizeof(thirdList[0])},
        {fourthList, sizeof(fourthList) / sizeof(fourthList[0])}
    };
    const size_t listCount = sizeof(lists) / sizeof(lists[0]);

    cout << "Исходные списки:" << endl;
    for (size_t i = 0; i < listCount; ++i) {
        cout << "Список " << i + 1 << ": [";
        for (size_t j = 0; j < lists[i].size; ++j) {
            cout << lists[i].values[j];
            if (j + 1 < lists[i].size) {
                cout << ", ";
            }
        }
        cout << "]" << endl;
    }

    size_t mergedSize = 0;
    int* merged = mergeKSortedLists(lists, listCount, mergedSize);

    cout << "Результат слияния: [";
    for (size_t i = 0; i < mergedSize; ++i) {
        cout << merged[i];
        if (i + 1 < mergedSize) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
    delete[] merged;

    // Проверка обработки операций над пустыми структурами.
    cout << "\n5. ПРОВЕРКА ОБРАБОТКИ ПУСТЫХ СТРУКТУР" << endl;
    try {
        MinStack<int> emptyStack;
        emptyStack.pop();
    } catch (const underflow_error& error) {
        cout << "Стек: " << error.what() << endl;
    }

    try {
        MinQueue<int> emptyQueue;
        emptyQueue.dequeue();
    } catch (const underflow_error& error) {
        cout << "Очередь: " << error.what() << endl;
    }

    try {
        MinDeque<int> emptyDeque;
        emptyDeque.pop_back();
    } catch (const underflow_error& error) {
        cout << "Дек: " << error.what() << endl;
    }

    try {
        PriorityQueue<int> emptyPriorityQueue;
        emptyPriorityQueue.top();
    } catch (const underflow_error& error) {
        cout << "Приоритетная очередь: " << error.what() << endl;
    }

    cout << "\nВсе демонстрации завершены." << endl;
    return 0;
}
