#include <iostream>
#include <string> 
#include <stdexcept> 
#include <vector>
//стек
template <typename T>
class Stack {
private:
    T* data;           //элементы стека
    T* minData;        //минимумы на каждом уровне
    int topIndex;
    int capacity;      //вместимость массива

    //увеличение размера массивов в 2 раза, когда место закончилось
    void resize() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];
        T* newMinData = new T[newCapacity];
        for (int i = 0; i <= topIndex; i++) {
            newData[i] = data[i];
            newMinData[i] = minData[i];
        }
        delete[] data;
        delete[] minData;
        data = newData;
        minData = newMinData;
        capacity = newCapacity;
    }

public:
    //конструктор: выделяет память под initialCapacity элементов
    Stack(int initialCapacity = 10) : capacity(initialCapacity), topIndex(-1) {
        data = new T[capacity];
        minData = new T[capacity];
    }


    ~Stack() { delete[] data; delete[] minData; }

    //добавление элемента на вершину стека
    void push(const T& value) {
        if (topIndex >= capacity - 1) resize();
        ++topIndex;
        data[topIndex] = value;
        //если стек был пуст — минимум = value,
        //иначе минимум = min(предыдущий минимум, value)
        if (topIndex == 0)
            minData[topIndex] = value;
        else
            minData[topIndex] = (value < minData[topIndex - 1]) ? value : minData[topIndex - 1];
    }

    //извлечение элемента с вершины (с удалением)
    T pop() {
        if (isEmpty()) throw std::underflow_error("Stack is empty");
        return data[topIndex--];
    }

    //просмотр вершины без удаления
    T top() const {
        if (isEmpty()) throw std::underflow_error("Stack is empty");
        return data[topIndex];
    }

    //минимум всего стека за O(1) — просто вершина minData
    T getMin() const {
        if (isEmpty()) throw std::underflow_error("Stack is empty");
        return minData[topIndex];
    }

    bool isEmpty() const { return topIndex == -1; }
    int size() const { return topIndex + 1; }
};




template <typename T>
class Queue {
private:
    T* data;            //буфер для хранения элементов очереди
    T* minData;         //минимумы
    int frontIndex;     //индекс начала очереди
    int rearIndex;      //индекс конца очереди
    int count;          //количество элементов в очереди
    int capacity;       //вместимость буфера

    //увеличение буфера в 2 раза, когда место закончилось.
    void resize() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];
        T* newMinData = new T[newCapacity];
        for (int i = 0; i < count; i++) {
            //копируем элементы в логическом порядке: от frontIndex до конца очереди
            newData[i] = data[(frontIndex + i) % capacity];
            newMinData[i] = minData[(frontIndex + i) % capacity];
        }
        delete[] data;
        delete[] minData;
        data = newData;
        minData = newMinData;
        frontIndex = 0;
        rearIndex = count;   //конец за последним элементом
        capacity = newCapacity;
    }

public:

    Queue(int initialCapacity = 10)
        : capacity(initialCapacity), frontIndex(0), rearIndex(0), count(0) {
        data = new T[capacity];
        minData = new T[capacity];
    }


    ~Queue() { delete[] data; delete[] minData; }

    // добавление элемента в конец очереди
    void enqueue(const T& value) {
        if (count >= capacity) resize();          //смотрим есть ли место, если нет расширеям
        data[rearIndex] = value;                  //кладём элемент в конец
        //обновляем минимум для новой позиции:
        // если очередь была пуста — минимум = value,
        // иначе минимум = min(предыдущий минимум очереди, value)
        if (count == 0)
            minData[rearIndex] = value;
        else {
            int prevRear = (rearIndex - 1 + capacity) % capacity;
            minData[rearIndex] = (value < minData[prevRear]) ? value : minData[prevRear];
        }
        rearIndex = (rearIndex + 1) % capacity;   // Сдвигаем конец по кругу
        count++;                                  // Увеличиваем размер
    }

    // Извлечение элемента из начала очереди (с удалением)
    T dequeue() {
        if (isEmpty()) throw std::underflow_error("Queue is empty");
        T value = data[frontIndex];               // запоминаем первый элемент
        frontIndex = (frontIndex + 1) % capacity; // сдвигаем начало по кругу
        count--;                                  // уменьшаем размер
        return value;
    }

    // просмотр первого элемента без удаления
    T front() const {
        if (isEmpty()) throw std::underflow_error("Queue is empty");
        return data[frontIndex];
    }

    // минимум всей очереди O(1) вершина minData на frontIndex
    T getMin() const {
        if (isEmpty()) throw std::underflow_error("Queue is empty");
        return minData[frontIndex];
    }

    bool isEmpty() const { return count == 0; }   // пуста ли очередь
    int size() const { return count; }            // количество элементов
};


template <typename T>
class Deque {
private:
    // структура одного элемента дека, в ней хранятся само значение и указатели на соседние элементы
    struct Node {
        T data;
        Node* prev;
        Node* next;

        // при создании нового элемента записываем значение, а указатели пока оставляем пустыми
        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    // отдельная структура для хранения минимальных элементов
    // она нужна, чтобы можно было находить минимальное значение за постоянное время
    struct MinNode {
        T data;
        MinNode* next;

        MinNode(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;       // указатель на первый элемент дека
    Node* tail;       // указатель на последний элемент дека
    MinNode* minHead; // указатель на последний найденный минимум, который сейчас является актуальным
    int count;        // переменная для хранения количества элементов в деке

public:
    // конструктор, при создании дека все указатели устанавливаются в nullptr, а количество элементов равно нулю
    Deque() : head(nullptr), tail(nullptr), minHead(nullptr), count(0) {}

    // деструктор, который освобождает память всех элементов дека и списка минимумов
    // это необходимо, чтобы после завершения работы программы не оставалась занятая память
    ~Deque() {
        // поочередно удаляем все элементы основного дека
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        // аналогично освобождаем память, занятую списком минимальных элементов
        while (minHead != nullptr) {
            MinNode* temp = minHead;
            minHead = minHead->next;
            delete temp;
        }
    }

    // добавление нового элемента в начало дека
    void push_front(const T& value) {
        Node* newNode = new Node(value); // создаем новый узел с переданным значением

        // если дек пустой, новый элемент становится одновременно первым и последним
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            // связываем новый элемент с текущим первым элементом
            newNode->next = head;
            head->prev = newNode;

            // перемещаем указатель на начало дека на новый элемент
            head = newNode;
        }

        // если список минимумов пустой или новое значение меньше либо равно текущему минимуму
        // добавляем его в начало списка минимумов
        if (minHead == nullptr || value <= minHead->data) {
            MinNode* newMin = new MinNode(value);
            newMin->next = minHead;
            minHead = newMin;
        }

        count++; // увеличиваем количество элементов
    }

    // добавление нового элемента в конец дека
    void push_back(const T& value) {
        Node* newNode = new Node(value); // создаем новый узел

        // если дек пустой, новый элемент становится его началом и концом
        if (tail == nullptr) {
            head = tail = newNode;
        }
        else {
            // связываем новый элемент с текущим последним элементом
            tail->next = newNode;
            newNode->prev = tail;

            // перемещаем указатель на конец дека
            tail = newNode;
        }

        // проверяем, может ли добавленный элемент стать новым минимумом
        // если он меньше или равен текущему минимуму, сохраняем его
        if (minHead == nullptr || value <= minHead->data) {
            MinNode* newMin = new MinNode(value);
            newMin->next = minHead;
            minHead = newMin;
        }

        count++; // увеличиваем количество элементов
    }

    // удаление элемента из начала дека
    T pop_front() {
        // если дек пустой, удалять нечего, поэтому выбрасываем исключение
        if (isEmpty())
            throw std::underflow_error("Deque is empty");

        Node* temp = head; // сохраняем указатель на удаляемый элемент
        T value = temp->data; // сохраняем его значение, чтобы вернуть после удаления

        // перемещаем начало дека на следующий элемент
        head = head->next;

        // если после удаления элементы остались, убираем у нового первого элемента ссылку на предыдущий
        if (head != nullptr)
            head->prev = nullptr;
        else
            tail = nullptr; // если дек стал пустым, обнуляем и указатель на конец

        delete temp; // освобождаем память удаленного узла

        // если удаленное значение было текущим минимумом, удаляем его из списка минимумов
        if (minHead != nullptr && value == minHead->data) {
            MinNode* tempMin = minHead;
            minHead = minHead->next;
            delete tempMin;
        }

        count--; // уменьшаем количество элементов
        return value; // возвращаем значение удаленного элемента
    }

    // удаление элемента из конца дека
    T pop_back() {
        // проверяем, что дек не пустой
        if (isEmpty())
            throw std::underflow_error("Deque is empty");

        Node* temp = tail; // сохраняем указатель на последний элемент
        T value = temp->data; // сохраняем значение удаляемого элемента

        // перемещаем конец дека на предыдущий элемент
        tail = tail->prev;

        // если элементы остались, убираем у нового последнего элемента ссылку на следующий
        if (tail != nullptr)
            tail->next = nullptr;
        else
            head = nullptr; // если дек опустел, обнуляем указатель на начало

        delete temp; // удаляем старый последний элемент

        // проверяем, являлся ли удаленный элемент текущим минимумом
        // если да, убираем его из списка минимумов, чтобы минимум оставался актуальным
        if (minHead != nullptr && value == minHead->data) {
            MinNode* tempMin = minHead;
            minHead = minHead->next;
            delete tempMin;
        }

        count--; // уменьшаем количество элементов
        return value; // возвращаем удаленное значение
    }

    // получение первого элемента без его удаления
    T front() const {
        if (isEmpty())
            throw std::underflow_error("Deque is empty");

        return head->data;
    }

    // получение последнего элемента без его удаления
    T back() const {
        if (isEmpty())
            throw std::underflow_error("Deque is empty");

        return tail->data;
    }

    // получение минимального элемента за O(1)
    // так как минимальное значение всегда находится в начале списка минимумов, перебирать дек не нужно
    T getMin() const {
        if (isEmpty())
            throw std::underflow_error("Deque is empty");

        return minHead->data;
    }

    // проверка дека на пустоту, если количество элементов равно нулю, возвращаем true
    bool isEmpty() const {
        return count == 0;
    }

    // возвращаем текущее количество элементов в деке
    int size() const {
        return count;
    }
};


bool isPalindrome(const std::string& str) {
    Deque<char> dq;


    for (char ch : str) {
        dq.push_back(ch);
    }


    while (dq.size() > 1) {
        if (dq.pop_front() != dq.pop_back())
            return false;
    }

    return true;
}


template <typename T>
class PriorityQueue {
private:
    T* heap;
    int count;
    int capacity;

    // увеличиваем размер массива, если в нем закончилось свободное место
    void resize() {
        int newCapacity = capacity * 2;
        T* newHeap = new T[newCapacity];

        // копируем все элементы из старого массива в новый
        for (int i = 0; i < count; i++) {
            newHeap[i] = heap[i];
        }

        delete[] heap; // освобождаем память старого массива
        heap = newHeap;
        capacity = newCapacity;
    }

    // перемещаем элемент вверх, чтобы восстановить порядок минимальной кучи
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2; // находим индекс родительского элемента

            // если текущий элемент меньше родителя, меняем их местами
            if (heap[index] < heap[parent]) {
                std::swap(heap[index], heap[parent]);
                index = parent; // продолжаем проверку выше
            }
            else {
                break;
            }
        }
    }

    // перемещаем элемент вниз, чтобы восстановить порядок минимальной кучи
    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;  // индекс левого потомка
            int right = 2 * index + 2; // индекс правого потомка
            int smallest = index;

            // проверяем, существует ли левый потомок и меньше ли он текущего элемента
            if (left < count && heap[left] < heap[smallest]) {
                smallest = left;
            }

            // проверяем правого потомка и сравниваем его с наименьшим найденным элементом
            if (right < count && heap[right] < heap[smallest]) {
                smallest = right;
            }

            // если текущий элемент уже минимальный, завершаем перемещение
            if (smallest == index) {
                break;
            }

            // меняем местами текущий элемент и наименьшего потомка
            std::swap(heap[index], heap[smallest]);
            index = smallest;
        }
    }

public:
    // конструктор, выделяем память под массив и устанавливаем начальные значения
    PriorityQueue(int initialCapacity = 10) : capacity(initialCapacity), count(0) {
        if (capacity < 1) {
            capacity = 10;
        }

        heap = new T[capacity];
    }

    // деструктор, освобождаем память, занятую массивом
    ~PriorityQueue() {
        delete[] heap;
    }

    // добавление нового элемента в очередь с приоритетом
    void push(const T& value) {
        // если массив заполнен, увеличиваем его размер
        if (count >= capacity) {
            resize();
        }

        heap[count] = value; // записываем новый элемент в конец массива
        heapifyUp(count);    // перемещаем его на подходящее место
        count++;
    }

    // удаление минимального элемента из очереди
    T pop() {
        if (isEmpty()) {
            throw std::underflow_error("PriorityQueue is empty");
        }

        T minValue = heap[0]; // сохраняем минимальный элемент

        // перемещаем последний элемент на место удаляемого
        heap[0] = heap[count - 1];
        count--;

        heapifyDown(0); // восстанавливаем порядок элементов в куче

        return minValue;
    }

    // получение минимального элемента без его удаления
    T top() const {
        if (isEmpty()) {
            throw std::underflow_error("PriorityQueue is empty");
        }

        return heap[0];
    }

    // проверка очереди на пустоту
    bool isEmpty() const {
        return count == 0;
    }

    // получение количества элементов в очереди
    int size() const {
        return count;
    }
};

// структура для хранения значения и номера списка, из которого оно взято
struct ListNode {
    int value;
    int listIndex;

    ListNode() : value(0), listIndex(0) {}

    ListNode(int v, int i) : value(v), listIndex(i) {}

    bool operator<(const ListNode& other) const {
        return value < other.value;
    }

    bool operator>(const ListNode& other) const {
        return value > other.value;
    }
};

// функция объединения k отсортированных списков в один отсортированный список
std::vector<int> mergeKLists(const std::vector<std::vector<int>>& lists) {
    PriorityQueue<ListNode> pq;

    // храним позицию следующего элемента для каждого списка
    std::vector<int> positions(lists.size(), 0);

    // добавляем первые элементы всех непустых списков в очередь
    for (int i = 0; i < lists.size(); i++) {
        if (!lists[i].empty()) {
            pq.push(ListNode(lists[i][0], i));
            positions[i] = 1; // следующий элемент будет иметь индекс 1
        }
    }

    std::vector<int> result;

    // продолжаем работу, пока в очереди остаются элементы
    while (!pq.isEmpty()) {
        ListNode current = pq.pop(); // извлекаем минимальный элемент

        // добавляем его значение в итоговый список
        result.push_back(current.value);

        // определяем, из какого списка был взят элемент
        int index = current.listIndex;

        // если в исходном списке остались элементы, добавляем следующий
        if (positions[index] < lists[index].size()) {
            int nextValue = lists[index][positions[index]];

            pq.push(ListNode(nextValue, index));

            positions[index]++; // переходим к следующему элементу списка
        }
    }

    return result;
}



int main() {
    setlocale(LC_ALL, "ru");
    // проверка стека
    Stack<int> st;

    st.push(10);
    st.push(5);
    st.push(8);
    st.push(3);

    std::cout << "Минимум в стеке: " << st.getMin() << std::endl;

    // проверка очереди
    Queue<int> q;

    q.enqueue(15);
    q.enqueue(7);
    q.enqueue(12);
    q.enqueue(4);

    std::cout << "Минимум в очереди: " << q.getMin() << std::endl;

    // проверка дека
    Deque<int> d;

    d.push_back(10);
    d.push_back(5);
    d.push_front(2);
    d.push_front(8);

    std::cout << "Минимум в деке: " << d.getMin() << std::endl;

    // объединение k отсортированных списков
    std::vector<std::vector<int>> lists = {
        {1, 4, 7},
        {2, 5, 8},
        {3, 6, 9}
    };

    std::vector<int> result = mergeKLists(lists);

    std::cout << "Объединенный список: ";
    for (int x : result) {
        std::cout << x << " ";
    }

    std::cout << std::endl;


}