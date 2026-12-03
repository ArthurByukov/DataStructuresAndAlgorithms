# Лабораторная работа №5

## Стек, очередь, дек, приоритетная очередь

**Выполнил:** Бюков Артур Мухарбиевич  
**Группа:** ПИЖ-б-о-25-1  
**Вариант:** 4  
**Язык программирования:** C++14

---

## 1. Цель работы

Цель работы — изучить принципы работы стека, очереди, дека и приоритетной очереди, реализовать эти структуры данных самостоятельно, освоить принципы LIFO и FIFO, научиться находить минимальный элемент за постоянное время и применять двоичную кучу для слияния нескольких отсортированных списков.

## 2. Теоретическая часть

### 2.1. Стек

Стек — линейная структура данных, работающая по принципу LIFO (*Last In — First Out*): последним добавленный элемент извлекается первым. Добавление и удаление выполняются с одной стороны — с вершины стека.

Основные операции:

| Операция | Назначение | Сложность |
|---|---|---:|
| `push(value)` | Добавление элемента | O(1) амортизированно |
| `pop()` | Удаление верхнего элемента | O(1) |
| `top()` | Получение верхнего элемента | O(1) |
| `getMin()` | Получение минимального элемента | O(1) |
| `isEmpty()` | Проверка пустоты | O(1) |
| `size()` | Получение количества элементов | O(1) |

Для получения минимума за O(1) используется дополнительный массив. Для каждой позиции основного стека в нём хранится минимальное значение среди элементов от начала стека до этой позиции. Поэтому после добавления или удаления элемента текущий минимум можно получить по последней занятой позиции дополнительного массива.

### 2.2. Очередь

Очередь работает по принципу FIFO (*First In — First Out*): первым извлекается элемент, который был добавлен раньше остальных. Добавление происходит в конец, удаление — из начала.

Для поиска минимума используется монотонная вспомогательная очередь. В ней сохраняются только потенциальные минимумы в порядке их появления. При добавлении нового элемента из конца вспомогательной очереди удаляются значения, которые больше нового: они уже не смогут стать минимумом раньше него. При удалении из основной очереди удаляется и соответствующий элемент из начала вспомогательной очереди.

| Операция | Назначение | Сложность |
|---|---|---:|
| `enqueue(value)` | Добавление в конец | O(1) амортизированно |
| `dequeue()` | Удаление из начала | O(1) амортизированно |
| `front()` | Получение первого элемента | O(1) |
| `getMin()` | Получение минимального элемента | O(1) |
| `isEmpty()` | Проверка пустоты | O(1) |
| `size()` | Получение количества элементов | O(1) |

Каждый элемент один раз добавляется во вспомогательную очередь и не более одного раза удаляется из неё. Поэтому суммарная стоимость операций над вспомогательной очередью линейна, а амортизированная стоимость одной операции — O(1). При этом отдельное добавление может удалить несколько устаревших кандидатов.

### 2.3. Дек

Дек (*Double-Ended Queue*) — структура данных, в которой добавлять и удалять элементы можно с обоих концов. В работе дек реализован на основе двусвязного списка. Для быстрого получения минимального значения используется дополнительная индексируемая min-heap, в которой хранятся указатели на узлы списка.

У каждого узла есть индекс его положения в куче. Благодаря этому при удалении элемента с любого конца соответствующий узел можно удалить из кучи и восстановить её свойства. Минимальный элемент всегда находится в корне кучи.

| Операция | Назначение | Сложность |
|---|---|---:|
| `push_front(value)` | Добавление в начало | O(log n) |
| `push_back(value)` | Добавление в конец | O(log n) |
| `pop_front()` | Удаление из начала | O(log n) |
| `pop_back()` | Удаление из конца | O(log n) |
| `front()` | Получение первого элемента | O(1) |
| `back()` | Получение последнего элемента | O(1) |
| `getMin()` | Получение минимального элемента | O(1) |
| `isEmpty()` | Проверка пустоты | O(1) |
| `size()` | Получение количества элементов | O(1) |

Дополнительная куча позволяет получать минимум за O(1), но требует O(log n) на добавление и удаление, поскольку после изменения состава дека необходимо восстановить свойства кучи.

### 2.4. Приоритетная очередь

Приоритетная очередь хранит элементы в соответствии с их приоритетом. В обычной реализации max-heap элемент с наибольшим значением находится в корне. Для слияния отсортированных списков используется min-heap: в корне находится наименьший из текущих элементов списков.

Двоичная куча хранится в динамическом массиве. Для узла с индексом `i` левый потомок имеет индекс `2 * i + 1`, правый — `2 * i + 2`, а родитель — `(i - 1) / 2`.

| Операция | Назначение | Сложность |
|---|---|---:|
| `push(value)` | Добавление элемента в кучу | O(log n) |
| `pop()` | Удаление элемента с наивысшим приоритетом | O(log n) |
| `top()` | Получение элемента с наивысшим приоритетом | O(1) |
| `isEmpty()` | Проверка пустоты | O(1) |
| `size()` | Получение количества элементов | O(1) |

### 2.5. Слияние K отсортированных списков

Для слияния K списков в min-heap помещается первый элемент каждого непустого списка. Затем алгоритм извлекает минимальный элемент, добавляет его в результирующий массив и помещает в кучу следующий элемент того списка, из которого был извлечён предыдущий. Процесс повторяется, пока куча не станет пустой.

Если N — общее количество элементов во всех списках, а K — число списков, алгоритм выполняется за O(N log K). Для кучи требуется O(K) дополнительной памяти, а для итогового массива — O(N).

## 3. Постановка задачи

Для варианта 4 необходимо реализовать четыре структуры и решить соответствующие задачи:

1. **Стек:** найти минимальный элемент в стеке за O(1).
2. **Очередь:** найти минимальный элемент в очереди за O(1).
3. **Дек:** найти минимальный элемент в деке за O(1).
4. **Приоритетная очередь:** объединить K отсортированных списков.

Для каждой структуры необходимо реализовать основные операции, корректно обрабатывать попытки удаления или получения элемента из пустой структуры и освобождать динамически выделенную память.

## 4. Листинг программы

Полная реализация всех четырёх структур и демонстрация их работы находятся в файле [`main.cpp`](main.cpp).

```cpp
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
```

## 5. Результаты работы

### Результат 1. Стек и очередь

[![Результат 1](screenshots/result1.png)](screenshots/result1.png)

### Результат 2. Дек

[![Результат 2](screenshots/result2.png)](screenshots/result2.png)

### Результат 3. Слияние K отсортированных списков

[![Результат 3](screenshots/result3.png)](screenshots/result3.png)

### Результат 4. Обработка пустых структур

[![Результат 4](screenshots/result4.png)](screenshots/result4.png)

### Пример вывода программы

```text
==================================================
ЛАБОРАТОРНАЯ РАБОТА №5. ВАРИАНТ 4
Стек, очередь, дек и приоритетная очередь
==================================================

1. СТЕК С ПОЛУЧЕНИЕМ МИНИМУМА ЗА O(1)
Стек: [8, 3, 6, 1]
Верхний элемент: 1
Минимальный элемент: 1
Удалённый элемент: 1
Стек после pop: [8, 3, 6]
Новый минимум: 3

2. ОЧЕРЕДЬ С ПОЛУЧЕНИЕМ МИНИМУМА ЗА O(1)
Размер очереди: 4
Первый элемент: 8
Минимальный элемент: 1
Извлечённый элемент: 8
Первый элемент после dequeue: 3
Минимум после dequeue: 1
После добавления 3 и 2 минимум: 1
3 6 1 3 2
Очередь пуста: да

3. ДЕК С ПОЛУЧЕНИЕМ МИНИМУМА ЗА O(1)
Дек: [1, 3, 8, 6]
Первый элемент: 1
Последний элемент: 6
Минимальный элемент: 1
Удалён первый элемент: 1
Дек после pop_front: [3, 8, 6]
Минимум после удаления: 3
Удалён последний элемент: 6
Дек после pop_back: [3, 8]
Минимум: 3

4. СЛИЯНИЕ K ОТСОРТИРОВАННЫХ СПИСКОВ
Исходные списки:
Список 1: [1, 4, 7, 10]
Список 2: [2, 5, 8, 11]
Список 3: [3, 6, 9, 12]
Список 4: [0, 13, 14]
Результат слияния: [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14]

5. ПРОВЕРКА ОБРАБОТКИ ПУСТЫХ СТРУКТУР
Стек: Нельзя выполнить pop: стек пуст
Очередь: Нельзя выполнить dequeue: очередь пуста
Дек: Нельзя выполнить pop_back: дек пуст
Приоритетная очередь: Нельзя выполнить top: приоритетная очередь пуста

Все демонстрации завершены.
```

## 6. Анализ сложности

| Структура | Операция | Временная сложность | Пояснение |
|---|---|---:|---|
| Стек | `push` | O(1) амортизированно | При расширении массива требуется копирование элементов |
| Стек | `pop` | O(1) | Уменьшается индекс вершины |
| Стек | `top` | O(1) | Обращение к последнему элементу |
| Стек | `getMin` | O(1) | Минимум хранится в дополнительном массиве |
| Очередь | `enqueue` | O(1) амортизированно | Добавление в кольцевой буфер и обновление кандидатов минимума |
| Очередь | `dequeue` | O(1) амортизированно | Удаление из кольцевого буфера и, при необходимости, из очереди минимумов |
| Очередь | `front` | O(1) | Доступ по индексу начала |
| Очередь | `getMin` | O(1) | Минимум находится в начале монотонной очереди |
| Дек | `push_front`, `push_back` | O(log n) | Добавление узла и восстановление min-heap |
| Дек | `pop_front`, `pop_back` | O(log n) | Удаление узла из списка и индексируемой кучи |
| Дек | `front`, `back` | O(1) | Доступ через указатели `head` и `tail` |
| Дек | `getMin` | O(1) | Минимум находится в корне кучи |
| Приоритетная очередь | `push` | O(log n) | Просеивание вверх |
| Приоритетная очередь | `pop` | O(log n) | Просеивание вниз |
| Приоритетная очередь | `top` | O(1) | Доступ к корню кучи |
| Слияние K списков | `mergeKSortedLists` | O(N log K) | Для каждого из N элементов выполняется операция с кучей размера не более K |

## 7. Ответы на контрольные вопросы

**1. В чём заключается принцип работы стека (LIFO)?**

LIFO означает «последним пришёл — первым ушёл». Последний добавленный элемент находится на вершине и извлекается первым. Добавление и удаление выполняются с одного конца структуры.

**2. В чём заключается принцип работы очереди (FIFO)?**

FIFO означает «первым пришёл — первым ушёл». Элемент, который был добавлен раньше остальных, извлекается первым. Новые элементы добавляются в конец, а удаляются из начала.

**3. Чем дек отличается от обычной очереди?**

В обычной очереди добавление выполняется в конец, а удаление — из начала. В деке можно добавлять и удалять элементы как с начала, так и с конца.

**4. Что такое приоритетная очередь? Где она применяется?**

Приоритетная очередь — структура данных, в которой элементы извлекаются в соответствии с приоритетом, а не только по времени добавления. Она применяется в алгоритмах поиска кратчайшего пути, планировании задач, обработке событий и слиянии отсортированных последовательностей.

**5. Как реализовать стек на основе динамического массива?**

Нужно хранить массив, количество элементов и его ёмкость. При добавлении элемент записывается в свободную ячейку в конце массива. Если места нет, выделяется массив большей ёмкости, элементы копируются, а старая память освобождается. Удаление выполняется уменьшением количества элементов.

**6. Как реализовать очередь на основе кольцевого буфера?**

В кольцевом буфере хранятся массив, индекс начала, индекс конца и количество элементов. После добавления или удаления индекс перемещается по кругу с помощью остатка от деления на ёмкость. Благодаря этому не требуется сдвигать остальные элементы.

**7. Почему приоритетную очередь обычно реализуют на куче?**

Двоичная куча позволяет быстро получать элемент с наивысшим приоритетом: он хранится в корне. Добавление и удаление требуют O(log n), а получение верхнего элемента — O(1). Это эффективнее полного поиска максимального или минимального элемента перед каждым извлечением.

**8. Какова сложность операций push и pop в стеке?**

Обе операции имеют сложность O(1), если ёмкости достаточно. При расширении динамического массива `push` может потребовать O(n), поэтому его амортизированная сложность равна O(1).

**9. Какова сложность операций enqueue и dequeue в очереди?**

При использовании кольцевого буфера обе операции выполняются за O(1), если не требуется расширение массива. Для очереди с дополнительной монотонной структурой минимум также поддерживается за амортизированное O(1): каждый элемент добавляется и удаляется из неё не более одного раза.

**10. Какова сложность операций в приоритетной очереди? Почему?**

Добавление и удаление имеют сложность O(log n), поскольку элемент может переместиться по высоте двоичной кучи. Получение верхнего элемента выполняется за O(1), так как он находится в корне.

**11. Как проверить правильность расстановки скобок с помощью стека?**

При встрече открывающей скобки её помещают в стек. При встрече закрывающей проверяют, что стек не пуст и верхняя скобка является соответствующей открывающей; затем удаляют её. После обработки всей строки скобки расставлены правильно, если стек пуст и несовпадений не было.

**12. Как реализовать очередь на двух стеках? Какова сложность?**

Используются стек входящих и стек исходящих элементов. Добавление помещает элемент во входящий стек. При удалении, если исходящий стек пуст, все элементы переносятся в него из входящего, после чего извлекается его вершина. Каждая операция имеет амортизированную сложность O(1), хотя отдельный перенос может занимать O(n).

**13. Как реализовать дек на основе двусвязного списка?**

Каждый узел содержит данные и указатели `prev` и `next`. Список хранит `head` и `tail`. Добавление и удаление с обоих концов выполняются изменением нескольких указателей, поэтому базовые операции дека занимают O(1), если не учитывать дополнительные структуры для поддержания минимума.

**14. Как реализовать дек на основе кольцевого буфера?**

Нужно использовать массив, индекс начала и количество элементов. При добавлении в начало индекс начала уменьшается по кругу, при добавлении в конец элемент записывается после последнего. При удалении соответствующий индекс или количество элементов изменяются. Если массив заполнен, его ёмкость увеличивается, а элементы переносятся в правильном порядке.

**15. Как реализовать стек с поддержкой получения минимума за O(1)?**

Вместе с основным стеком поддерживается дополнительный стек или массив минимумов. При добавлении сохраняется меньшее из нового значения и текущего минимума. При удалении верхнего элемента удаляется соответствующая запись о минимуме. Тогда текущий минимум всегда доступен на вершине дополнительной структуры за O(1).

## 8. Выводы

В ходе лабораторной работы были реализованы стек, очередь, дек и приоритетная очередь. Были изучены принципы LIFO и FIFO, способы хранения элементов в динамическом массиве и связном списке, а также работа двоичной кучи.

Для стека, очереди и дека реализовано получение минимального элемента за O(1). Для очереди использована монотонная вспомогательная очередь, а для дека — индексируемая min-heap. Для приоритетной очереди реализован алгоритм слияния K отсортированных списков с временной сложностью O(N log K).

Также были закреплены навыки управления динамической памятью, обработки пустых структур и анализа временной сложности операций.

## 9. Ссылка на Git-репозиторий

[DataStructuresAndAlgorithms — GitHub](https://github.com/ArthurByukov/DataStructuresAndAlgorithms)
