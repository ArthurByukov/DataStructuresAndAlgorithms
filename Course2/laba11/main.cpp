#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <stdexcept>
#include <vector>

using namespace std;

class GraphMatrix {
private:
    int vertexCount;
    vector<vector<int>> matrix;

    void checkVertex(int vertex) const {
        if (vertex < 0 || vertex >= vertexCount) {
            throw out_of_range("Номер вершины находится вне диапазона графа");
        }
    }

    void dfsFromMatrix(int vertex, const vector<vector<int>>& graph,
                       vector<bool>& visited, vector<int>& order) const {
        visited[vertex] = true;
        order.push_back(vertex);
        for (int neighbor = 0; neighbor < vertexCount; ++neighbor) {
            if (graph[vertex][neighbor] && !visited[neighbor]) {
                dfsFromMatrix(neighbor, graph, visited, order);
            }
        }
    }

public:
    explicit GraphMatrix(int vertices)
        : vertexCount(vertices), matrix(vertices, vector<int>(vertices, 0)) {
        if (vertices < 0) throw invalid_argument("Количество вершин не может быть отрицательным");
    }

    void addEdge(int from, int to) {
        checkVertex(from);
        checkVertex(to);
        matrix[from][to] = 1;
    }

    void removeEdge(int from, int to) {
        checkVertex(from);
        checkVertex(to);
        matrix[from][to] = 0;
    }

    void printMatrix() const {
        cout << "Матрица смежности:\n";
        for (const vector<int>& row : matrix) {
            for (int value : row) cout << value << ' ';
            cout << '\n';
        }
    }

    vector<int> dfs(int start) const {
        checkVertex(start);
        vector<bool> visited(vertexCount, false);
        vector<int> order;
        dfsFromMatrix(start, matrix, visited, order);
        return order;
    }

    vector<int> bfs(int start) const {
        checkVertex(start);
        vector<bool> visited(vertexCount, false);
        vector<int> order;
        queue<int> pending;
        visited[start] = true;
        pending.push(start);

        while (!pending.empty()) {
            int vertex = pending.front();
            pending.pop();
            order.push_back(vertex);
            for (int neighbor = 0; neighbor < vertexCount; ++neighbor) {
                if (matrix[vertex][neighbor] && !visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }
        return order;
    }

    bool isStronglyConnected() const {
        if (vertexCount == 0) return false;
        vector<bool> visited(vertexCount, false);
        vector<int> order;
        dfsFromMatrix(0, matrix, visited, order);
        if (order.size() != static_cast<size_t>(vertexCount)) return false;

        vector<vector<int>> transposed(vertexCount, vector<int>(vertexCount, 0));
        for (int i = 0; i < vertexCount; ++i) {
            for (int j = 0; j < vertexCount; ++j) {
                transposed[j][i] = matrix[i][j];
            }
        }

        fill(visited.begin(), visited.end(), false);
        order.clear();
        dfsFromMatrix(0, transposed, visited, order);
        return order.size() == static_cast<size_t>(vertexCount);
    }

    vector<vector<int>> weaklyConnectedComponents() const {
        vector<bool> visited(vertexCount, false);
        vector<vector<int>> components;

        for (int start = 0; start < vertexCount; ++start) {
            if (visited[start]) continue;
            vector<int> component;
            queue<int> pending;
            pending.push(start);
            visited[start] = true;

            while (!pending.empty()) {
                int vertex = pending.front();
                pending.pop();
                component.push_back(vertex);

                for (int neighbor = 0; neighbor < vertexCount; ++neighbor) {
                    if ((matrix[vertex][neighbor] || matrix[neighbor][vertex]) && !visited[neighbor]) {
                        visited[neighbor] = true;
                        pending.push(neighbor);
                    }
                }
            }
            components.push_back(component);
        }
        return components;
    }

    vector<int> shortestPathBFS(int start, int finish) const {
        checkVertex(start);
        checkVertex(finish);
        vector<int> previous(vertexCount, -1);
        vector<bool> visited(vertexCount, false);
        queue<int> pending;
        visited[start] = true;
        pending.push(start);

        while (!pending.empty()) {
            int vertex = pending.front();
            pending.pop();
            if (vertex == finish) break;

            for (int neighbor = 0; neighbor < vertexCount; ++neighbor) {
                if (matrix[vertex][neighbor] && !visited[neighbor]) {
                    visited[neighbor] = true;
                    previous[neighbor] = vertex;
                    pending.push(neighbor);
                }
            }
        }

        if (!visited[finish]) return {};
        vector<int> path;
        for (int vertex = finish; vertex != -1; vertex = previous[vertex]) {
            path.push_back(vertex);
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

void printOrder(const string& title, const vector<int>& order) {
    cout << title;
    for (int vertex : order) cout << vertex << ' ';
    cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа №11. Представление графов, DFS и BFS\n";

    GraphMatrix graph(8);
    const vector<pair<int, int>> edges = {
        {0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5},
        {3, 6}, {4, 6}, {5, 6}, {6, 7}, {7, 0}
    };
    for (const auto& edge : edges) graph.addEdge(edge.first, edge.second);

    cout << "\n=== Ориентированный граф, матрица смежности ===\n";
    graph.printMatrix();
    printOrder("DFS от вершины 0: ", graph.dfs(0));
    printOrder("BFS от вершины 0: ", graph.bfs(0));

    cout << "\nСлабые компоненты связности:\n";
    vector<vector<int>> components = graph.weaklyConnectedComponents();
    for (size_t i = 0; i < components.size(); ++i) {
        cout << "Компонента " << i + 1 << ": ";
        for (int vertex : components[i]) cout << vertex << ' ';
        cout << '\n';
    }

    cout << "Сильная связность: "
         << (graph.isStronglyConnected() ? "граф сильно связный" : "граф не является сильно связным") << '\n';

    vector<int> path = graph.shortestPathBFS(0, 7);
    cout << "Кратчайший путь из 0 в 7: ";
    if (path.empty()) {
        cout << "путь отсутствует\n";
    } else {
        printOrder("", path);
        cout << "Длина пути: " << path.size() - 1 << '\n';
    }

    graph.removeEdge(7, 0);
    cout << "\nПосле удаления ребра 7 -> 0:\n";
    cout << "Сильная связность: "
         << (graph.isStronglyConnected() ? "граф сильно связный" : "граф не является сильно связным") << '\n';
    cout << "Количество слабых компонент: " << graph.weaklyConnectedComponents().size() << '\n';

    return 0;
}
