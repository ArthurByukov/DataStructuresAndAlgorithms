#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace std;

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int value) : data(value), left(nullptr), right(nullptr) {}
};

void preOrder(TreeNode* node, vector<int>& result) {
    if (node == nullptr) return;
    result.push_back(node->data);
    preOrder(node->left, result);
    preOrder(node->right, result);
}

void inOrder(TreeNode* node, vector<int>& result) {
    if (node == nullptr) return;
    inOrder(node->left, result);
    result.push_back(node->data);
    inOrder(node->right, result);
}

void postOrder(TreeNode* node, vector<int>& result) {
    if (node == nullptr) return;
    postOrder(node->left, result);
    postOrder(node->right, result);
    result.push_back(node->data);
}

int maximumValue(TreeNode* node) {
    if (node == nullptr) return numeric_limits<int>::min();
    return max(node->data, max(maximumValue(node->left), maximumValue(node->right)));
}

void destroyTree(TreeNode* root) {
    if (root == nullptr) return;
    vector<TreeNode*> stack = {root};
    while (!stack.empty()) {
        TreeNode* node = stack.back();
        stack.pop_back();
        if (node->left) stack.push_back(node->left);
        if (node->right) stack.push_back(node->right);
        delete node;
    }
}

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;

    explicit BSTNode(int value) : key(value), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    BSTNode* root = nullptr;

    static BSTNode* insertNode(BSTNode* node, int key) {
        if (node == nullptr) return new BSTNode(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        return node;
    }

    static void printInOrder(BSTNode* node) {
        if (node == nullptr) return;
        printInOrder(node->left);
        cout << node->key << ' ';
        printInOrder(node->right);
    }

    static BSTNode* findMinimum(BSTNode* node) {
        while (node != nullptr && node->left != nullptr) node = node->left;
        return node;
    }

    static BSTNode* removeNode(BSTNode* node, int key) {
        if (node == nullptr) return nullptr;
        if (key < node->key) {
            node->left = removeNode(node->left, key);
        } else if (key > node->key) {
            node->right = removeNode(node->right, key);
        } else {
            if (node->left == nullptr) {
                BSTNode* replacement = node->right;
                delete node;
                return replacement;
            }
            if (node->right == nullptr) {
                BSTNode* replacement = node->left;
                delete node;
                return replacement;
            }
            BSTNode* successor = findMinimum(node->right);
            node->key = successor->key;
            node->right = removeNode(node->right, successor->key);
        }
        return node;
    }

    static int heightNode(BSTNode* node) {
        if (node == nullptr) return 0;
        return 1 + max(heightNode(node->left), heightNode(node->right));
    }

    static BSTNode* lowestCommonAncestor(BSTNode* node, int first, int second) {
        while (node != nullptr) {
            if (first < node->key && second < node->key) node = node->left;
            else if (first > node->key && second > node->key) node = node->right;
            else return node;
        }
        return nullptr;
    }

    static void destroy(BSTNode* node) {
        if (node == nullptr) return;
        vector<BSTNode*> stack = {node};
        while (!stack.empty()) {
            BSTNode* current = stack.back();
            stack.pop_back();
            if (current->left) stack.push_back(current->left);
            if (current->right) stack.push_back(current->right);
            delete current;
        }
    }

public:
    ~BinarySearchTree() {
        destroy(root);
    }

    void insert(int key) {
        root = insertNode(root, key);
    }

    bool search(int key) const {
        BSTNode* current = root;
        while (current != nullptr) {
            if (current->key == key) return true;
            current = key < current->key ? current->left : current->right;
        }
        return false;
    }

    bool remove(int key) {
        if (!search(key)) return false;
        root = removeNode(root, key);
        return true;
    }

    void print() const {
        printInOrder(root);
        cout << '\n';
    }

    int minimum() const {
        BSTNode* node = findMinimum(root);
        return node == nullptr ? numeric_limits<int>::min() : node->key;
    }

    int maximum() const {
        BSTNode* node = root;
        if (node == nullptr) return numeric_limits<int>::min();
        while (node->right != nullptr) node = node->right;
        return node->key;
    }

    int height() const {
        return heightNode(root);
    }

    int lca(int first, int second) const {
        if (!search(first) || !search(second)) return numeric_limits<int>::min();
        BSTNode* node = lowestCommonAncestor(root, first, second);
        return node == nullptr ? numeric_limits<int>::min() : node->key;
    }
};

void printSequence(const string& title, const vector<int>& values) {
    cout << title;
    for (int value : values) cout << value << ' ';
    cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа №9. Бинарное дерево и BST\n";

    TreeNode* tree = new TreeNode(10);
    tree->left = new TreeNode(5);
    tree->right = new TreeNode(15);
    tree->left->left = new TreeNode(3);
    tree->left->right = new TreeNode(7);
    tree->right->right = new TreeNode(20);
    tree->left->right->left = new TreeNode(6);
    tree->right->right->left = new TreeNode(18);

    vector<int> sequence;
    preOrder(tree, sequence);
    printSequence("Прямой обход: ", sequence);
    sequence.clear();
    inOrder(tree, sequence);
    printSequence("Симметричный обход: ", sequence);
    sequence.clear();
    postOrder(tree, sequence);
    printSequence("Обратный обход: ", sequence);
    cout << "Максимальный элемент бинарного дерева: " << maximumValue(tree) << '\n';
    destroyTree(tree);

    cout << "\n=== BST и наименьший общий предок ===\n";
    BinarySearchTree lcaTree;
    for (int key : {50, 30, 70, 20, 40, 60, 80, 35}) lcaTree.insert(key);
    cout << "Симметричный обход BST: ";
    lcaTree.print();
    cout << "LCA(20, 40): " << lcaTree.lca(20, 40) << '\n';
    cout << "LCA(20, 60): " << lcaTree.lca(20, 60) << '\n';
    cout << "Поиск 35: " << (lcaTree.search(35) ? "найден" : "не найден") << '\n';
    cout << "Поиск 99: " << (lcaTree.search(99) ? "найден" : "не найден") << '\n';

    cout << "\nПроверка трёх случаев удаления:\n";
    BinarySearchTree deletionTree;
    for (int key : {50, 30, 70, 20, 40, 60, 80, 65}) deletionTree.insert(key);
    cout << "Исходное дерево: ";
    deletionTree.print();
    cout << "Удаление листа 20: " << (deletionTree.remove(20) ? "выполнено" : "не выполнено") << '\n';
    cout << "Удаление узла 60 с одним потомком: "
         << (deletionTree.remove(60) ? "выполнено" : "не выполнено") << '\n';
    cout << "Удаление узла 70 с двумя потомками: "
         << (deletionTree.remove(70) ? "выполнено" : "не выполнено") << '\n';
    cout << "Дерево после удаления: ";
    deletionTree.print();

    cout << "\n=== BST из 20 случайных чисел ===\n";
    mt19937 generator(2026);
    uniform_int_distribution<int> distribution(1, 200);
    set<int> usedValues;
    vector<int> randomValues;
    while (randomValues.size() < 20) {
        int value = distribution(generator);
        if (usedValues.insert(value).second) randomValues.push_back(value);
    }

    BinarySearchTree randomTree;
    cout << "Исходные значения: ";
    for (int value : randomValues) {
        cout << value << ' ';
        randomTree.insert(value);
    }
    cout << "\nСимметричный обход: ";
    randomTree.print();
    cout << "Минимальный элемент: " << randomTree.minimum() << '\n';
    cout << "Максимальный элемент: " << randomTree.maximum() << '\n';
    cout << "Высота дерева: " << randomTree.height() << '\n';

    int keyToRemove = 0;
    cout << "Введите элемент для удаления: ";
    if (!(cin >> keyToRemove)) {
        cout << "Некорректный ввод.\n";
        return 1;
    }
    cout << "Удаление " << keyToRemove << ": "
         << (randomTree.remove(keyToRemove) ? "выполнено" : "элемент не найден") << '\n';
    cout << "BST после удаления: ";
    randomTree.print();

    return 0;
}
