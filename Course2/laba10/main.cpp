#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <memory>
#include <random>
#include <string>
#include <stdexcept>
#include <vector>

using namespace std;
using namespace chrono;

struct AVLNode {
    int key;
    int height;
    AVLNode* left;
    AVLNode* right;

    explicit AVLNode(int value) : key(value), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
private:
    AVLNode* root = nullptr;

    static int nodeHeight(AVLNode* node) {
        return node == nullptr ? 0 : node->height;
    }

    static void updateHeight(AVLNode* node) {
        if (node != nullptr) {
            node->height = 1 + max(nodeHeight(node->left), nodeHeight(node->right));
        }
    }

    static int balanceFactor(AVLNode* node) {
        return node == nullptr ? 0 : nodeHeight(node->left) - nodeHeight(node->right);
    }

    static AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* middle = x->right;
        x->right = y;
        y->left = middle;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    static AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* middle = y->left;
        y->left = x;
        x->right = middle;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    static AVLNode* balance(AVLNode* node) {
        if (node == nullptr) return nullptr;
        updateHeight(node);
        int factor = balanceFactor(node);

        if (factor > 1) {
            if (balanceFactor(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }

        if (factor < -1) {
            if (balanceFactor(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }

        return node;
    }

    static AVLNode* insertNode(AVLNode* node, int key) {
        if (node == nullptr) return new AVLNode(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        else return node;
        return balance(node);
    }

    static bool removeLeafNode(AVLNode*& node, int key) {
        if (node == nullptr) return false;

        bool removed = false;
        if (key < node->key) {
            removed = removeLeafNode(node->left, key);
        } else if (key > node->key) {
            removed = removeLeafNode(node->right, key);
        } else {
            if (node->left != nullptr || node->right != nullptr) return false;
            delete node;
            node = nullptr;
            return true;
        }

        if (removed) node = balance(node);
        return removed;
    }

    static void printInOrder(AVLNode* node) {
        if (node == nullptr) return;
        printInOrder(node->left);
        cout << node->key << ' ';
        printInOrder(node->right);
    }

    static void printSideways(AVLNode* node, int depth) {
        if (node == nullptr) return;
        printSideways(node->right, depth + 1);
        cout << string(static_cast<size_t>(depth) * 4, ' ') << node->key
             << " (h=" << node->height << ")\n";
        printSideways(node->left, depth + 1);
    }

    static void destroy(AVLNode* node) {
        if (node == nullptr) return;
        vector<AVLNode*> stack = {node};
        while (!stack.empty()) {
            AVLNode* current = stack.back();
            stack.pop_back();
            if (current->left) stack.push_back(current->left);
            if (current->right) stack.push_back(current->right);
            delete current;
        }
    }

public:
    ~AVLTree() {
        destroy(root);
    }

    void insert(int key) {
        root = insertNode(root, key);
    }

    bool search(int key) const {
        AVLNode* current = root;
        while (current != nullptr) {
            if (current->key == key) return true;
            current = key < current->key ? current->left : current->right;
        }
        return false;
    }

    bool removeLeaf(int key) {
        return removeLeafNode(root, key);
    }

    int height() const {
        return nodeHeight(root);
    }

    void printInOrder() const {
        printInOrder(root);
        cout << '\n';
    }

    void print() const {
        printSideways(root, 0);
    }
};

struct PlainBSTNode {
    int key;
    PlainBSTNode* left = nullptr;
    PlainBSTNode* right = nullptr;
    explicit PlainBSTNode(int value) : key(value) {}
};

class PlainBST {
private:
    PlainBSTNode* root = nullptr;

public:
    ~PlainBST() {
        if (root == nullptr) return;
        vector<PlainBSTNode*> stack = {root};
        while (!stack.empty()) {
            PlainBSTNode* node = stack.back();
            stack.pop_back();
            if (node->left) stack.push_back(node->left);
            if (node->right) stack.push_back(node->right);
            delete node;
        }
    }

    void insert(int key) {
        if (root == nullptr) {
            root = new PlainBSTNode(key);
            return;
        }
        PlainBSTNode* current = root;
        while (true) {
            if (key == current->key) return;
            if (key < current->key) {
                if (current->left == nullptr) {
                    current->left = new PlainBSTNode(key);
                    return;
                }
                current = current->left;
            } else {
                if (current->right == nullptr) {
                    current->right = new PlainBSTNode(key);
                    return;
                }
                current = current->right;
            }
        }
    }

    bool search(int key) const {
        PlainBSTNode* current = root;
        while (current != nullptr) {
            if (current->key == key) return true;
            current = key < current->key ? current->left : current->right;
        }
        return false;
    }
};

struct TrieNode {
    array<unique_ptr<TrieNode>, 26> children;
    bool isEndOfWord = false;
};

class Trie {
private:
    unique_ptr<TrieNode> root = make_unique<TrieNode>();

    static int indexOf(char character) {
        if (character < 'a' || character > 'z') {
            throw invalid_argument("Допускаются только строчные латинские буквы a-z");
        }
        return character - 'a';
    }

    static void collectWords(const TrieNode* node, string& current,
                             vector<string>& result, size_t limit) {
        if (node == nullptr || result.size() >= limit) return;
        if (node->isEndOfWord) result.push_back(current);

        for (int i = 0; i < 26 && result.size() < limit; ++i) {
            if (node->children[i]) {
                current.push_back(static_cast<char>('a' + i));
                collectWords(node->children[i].get(), current, result, limit);
                current.pop_back();
            }
        }
    }

public:
    void insert(const string& word) {
        TrieNode* current = root.get();
        for (char character : word) {
            int index = indexOf(character);
            if (!current->children[index]) {
                current->children[index] = make_unique<TrieNode>();
            }
            current = current->children[index].get();
        }
        current->isEndOfWord = true;
    }

    bool search(const string& word) const {
        const TrieNode* current = root.get();
        for (char character : word) {
            int index = indexOf(character);
            if (!current->children[index]) return false;
            current = current->children[index].get();
        }
        return current->isEndOfWord;
    }

    bool startsWith(const string& prefix) const {
        const TrieNode* current = root.get();
        for (char character : prefix) {
            int index = indexOf(character);
            if (!current->children[index]) return false;
            current = current->children[index].get();
        }
        return true;
    }

    vector<string> autocomplete(const string& prefix, size_t limit = 5) const {
        const TrieNode* current = root.get();
        for (char character : prefix) {
            int index = indexOf(character);
            if (!current->children[index]) return {};
            current = current->children[index].get();
        }

        vector<string> result;
        string word = prefix;
        collectWords(current, word, result, limit);
        return result;
    }
};

long long elapsedNanoseconds(steady_clock::time_point start,
                             steady_clock::time_point finish) {
    return duration_cast<nanoseconds>(finish - start).count();
}

void benchmarkTrees() {
    const vector<int> sizes = {1000, 5000, 10000};
    mt19937 generator(2026);

    cout << "\n=== Сравнение BST и AVL ===\n";
    cout << "N | Данные | AVL вставка, нс | BST вставка, нс | AVL поиск, нс | BST поиск, нс\n";

    for (int size : sizes) {
        vector<int> sortedValues(size);
        for (int i = 0; i < size; ++i) sortedValues[i] = i;
        vector<int> randomValues = sortedValues;
        shuffle(randomValues.begin(), randomValues.end(), generator);

        for (int mode = 0; mode < 2; ++mode) {
            const vector<int>& values = mode == 0 ? randomValues : sortedValues;
            AVLTree avl;
            PlainBST bst;

            auto start = steady_clock::now();
            for (int value : values) avl.insert(value);
            auto finish = steady_clock::now();
            long long avlInsert = elapsedNanoseconds(start, finish);

            start = steady_clock::now();
            for (int value : values) bst.insert(value);
            finish = steady_clock::now();
            long long bstInsert = elapsedNanoseconds(start, finish);

            volatile int found = 0;
            start = steady_clock::now();
            for (int value : values) if (avl.search(value)) ++found;
            finish = steady_clock::now();
            long long avlSearch = elapsedNanoseconds(start, finish);

            start = steady_clock::now();
            for (int value : values) if (bst.search(value)) ++found;
            finish = steady_clock::now();
            long long bstSearch = elapsedNanoseconds(start, finish);

            cout << size << " | " << (mode == 0 ? "Случайные" : "По порядку")
                 << " | " << avlInsert << " | " << bstInsert
                 << " | " << avlSearch << " | " << bstSearch << '\n';
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа №10. AVL-дерево и Trie\n";

    AVLTree avl;
    for (int key : {30, 20, 10, 25, 28, 40, 50, 22}) avl.insert(key);

    cout << "\n=== AVL-дерево ===\n";
    cout << "Симметричный обход: ";
    avl.printInOrder();
    cout << "Высота AVL-дерева: " << avl.height() << '\n';
    cout << "Поиск 28: " << (avl.search(28) ? "найден" : "не найден") << '\n';
    cout << "Поиск 99: " << (avl.search(99) ? "найден" : "не найден") << '\n';
    cout << "Удаление листа 22: " << (avl.removeLeaf(22) ? "выполнено" : "не выполнено") << '\n';
    cout << "AVL после удаления: ";
    avl.printInOrder();
    cout << "Структура AVL:\n";
    avl.print();

    cout << "\n=== Префиксное дерево Trie ===\n";
    Trie trie;
    const vector<string> words = {
        "cat", "car", "cart", "catfish", "dog", "dove", "carbon",
        "care", "camera", "cap", "cattle", "can", "candy", "apple"
    };
    for (const string& word : words) trie.insert(word);

    cout << "Поиск слова cat: " << (trie.search("cat") ? "найдено" : "не найдено") << '\n';
    cout << "Поиск слова ca: " << (trie.search("ca") ? "найдено" : "не найдено") << '\n';
    cout << "Наличие префикса ca: " << (trie.startsWith("ca") ? "да" : "нет") << '\n';
    cout << "Наличие префикса ba: " << (trie.startsWith("ba") ? "да" : "нет") << '\n';
    cout << "Автодополнение для префикса ca (топ-5):\n";
    for (const string& word : trie.autocomplete("ca", 5)) cout << word << '\n';

    benchmarkTrees();
    return 0;
}
