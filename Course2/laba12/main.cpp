#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <chrono>
#include <climits>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;
using namespace chrono;

const int INF = INT_MAX / 4;

struct DijkstraResult {
    vector<int> distance;
    vector<int> previous;
};

struct FloydResult {
    vector<vector<int>> distance;
    vector<vector<int>> next;
    bool hasNegativeCycle = false;
};

class DirectedWeightedGraph {
private:
    int vertexCount;
    vector<vector<pair<int, int>>> adjacency;
    vector<vector<int>> matrix;

    void checkVertex(int vertex) const {
        if (vertex < 0 || vertex >= vertexCount) {
            throw out_of_range("Номер вершины находится вне диапазона графа");
        }
    }

public:
    explicit DirectedWeightedGraph(int vertices)
        : vertexCount(vertices), adjacency(vertices),
          matrix(vertices, vector<int>(vertices, INF)) {
        if (vertices < 0) throw invalid_argument("Количество вершин не может быть отрицательным");
        for (int i = 0; i < vertices; ++i) matrix[i][i] = 0;
    }

    void addEdge(int from, int to, int weight) {
        checkVertex(from);
        checkVertex(to);

        if (weight < matrix[from][to]) {
            matrix[from][to] = weight;
            bool updated = false;
            for (auto& edge : adjacency[from]) {
                if (edge.first == to) {
                    edge.second = weight;
                    updated = true;
                    break;
                }
            }
            if (!updated) adjacency[from].push_back({to, weight});
        }
    }

    DijkstraResult dijkstra(int start) const {
        checkVertex(start);
        for (const auto& edges : adjacency) {
            for (const auto& edge : edges) {
                if (edge.second < 0) {
                    throw invalid_argument("Алгоритм Дейкстры не допускает отрицательные веса рёбер");
                }
            }
        }

        vector<int> distance(vertexCount, INF);
        vector<int> previous(vertexCount, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pending;

        distance[start] = 0;
        pending.push({0, start});

        while (!pending.empty()) {
            int currentDistance = pending.top().first;
            int vertex = pending.top().second;
            pending.pop();

            if (currentDistance != distance[vertex]) continue;

            for (const auto& edge : adjacency[vertex]) {
                int neighbor = edge.first;
                int weight = edge.second;
                if (distance[vertex] + weight < distance[neighbor]) {
                    distance[neighbor] = distance[vertex] + weight;
                    previous[neighbor] = vertex;
                    pending.push({distance[neighbor], neighbor});
                }
            }
        }

        return {distance, previous};
    }

    vector<int> restoreDijkstraPath(int start, int finish,
                                    const DijkstraResult& result) const {
        checkVertex(start);
        checkVertex(finish);
        if (result.distance[finish] == INF) return {};

        vector<int> path;
        for (int vertex = finish; vertex != -1; vertex = result.previous[vertex]) {
            path.push_back(vertex);
            if (vertex == start) break;
        }
        if (path.back() != start) return {};
        reverse(path.begin(), path.end());
        return path;
    }

    FloydResult floydWarshall() const {
        vector<vector<int>> distance = matrix;
        vector<vector<int>> next(vertexCount, vector<int>(vertexCount, -1));

        for (int i = 0; i < vertexCount; ++i) {
            for (int j = 0; j < vertexCount; ++j) {
                if (i == j) next[i][j] = i;
                else if (matrix[i][j] != INF) next[i][j] = j;
            }
        }

        for (int middle = 0; middle < vertexCount; ++middle) {
            for (int from = 0; from < vertexCount; ++from) {
                if (distance[from][middle] == INF) continue;
                for (int to = 0; to < vertexCount; ++to) {
                    if (distance[middle][to] == INF) continue;
                    int candidate = distance[from][middle] + distance[middle][to];
                    if (candidate < distance[from][to]) {
                        distance[from][to] = candidate;
                        next[from][to] = next[from][middle];
                    }
                }
            }
        }

        bool negativeCycle = false;
        for (int i = 0; i < vertexCount; ++i) {
            if (distance[i][i] < 0) negativeCycle = true;
        }

        return {distance, next, negativeCycle};
    }

    vector<int> restoreFloydPath(int from, int to,
                                 const vector<vector<int>>& next) const {
        checkVertex(from);
        checkVertex(to);
        if (next[from][to] == -1) return {};

        vector<int> path = {from};
        int current = from;
        for (int steps = 0; current != to && steps <= vertexCount; ++steps) {
            current = next[current][to];
            if (current == -1) return {};
            path.push_back(current);
        }
        if (path.back() != to) return {};
        return path;
    }

    int size() const {
        return vertexCount;
    }
};

void printPath(const vector<int>& path) {
    if (path.empty()) {
        cout << "путь отсутствует";
        return;
    }
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) cout << " -> ";
        cout << path[i];
    }
}

DirectedWeightedGraph makeRandomGraph(int vertices, mt19937& generator) {
    DirectedWeightedGraph graph(vertices);
    uniform_int_distribution<int> weightDistribution(1, 20);
    uniform_real_distribution<double> probability(0.0, 1.0);

    for (int vertex = 0; vertex + 1 < vertices; ++vertex) {
        graph.addEdge(vertex, vertex + 1, weightDistribution(generator));
    }

    for (int from = 0; from < vertices; ++from) {
        for (int to = 0; to < vertices; ++to) {
            if (from != to && probability(generator) < 0.12) {
                graph.addEdge(from, to, weightDistribution(generator));
            }
        }
    }
    return graph;
}

long long benchmarkDijkstra(const DirectedWeightedGraph& graph, int start,
                           int repetitions) {
    long long total = 0;
    volatile long long checksum = 0;
    for (int i = 0; i < repetitions; ++i) {
        auto begin = steady_clock::now();
        DijkstraResult result = graph.dijkstra(start);
        auto end = steady_clock::now();
        total += duration_cast<nanoseconds>(end - begin).count();
        checksum = checksum + result.distance.back();
    }
    return total / repetitions;
}

long long benchmarkFloyd(const DirectedWeightedGraph& graph, int repetitions) {
    long long total = 0;
    volatile long long checksum = 0;
    for (int i = 0; i < repetitions; ++i) {
        auto begin = steady_clock::now();
        FloydResult result = graph.floydWarshall();
        auto end = steady_clock::now();
        total += duration_cast<nanoseconds>(end - begin).count();
        checksum = checksum + result.distance[0].back();
    }
    return total / repetitions;
}

void compareAlgorithms() {
    const vector<int> sizes = {10, 20, 50, 100};
    mt19937 generator(2026);

    cout << "\n=== Сравнительный анализ алгоритмов ===\n";
    cout << "V | Дейкстра, нс | Флойд-Уоршелл, нс | Проверка расстояний\n";

    for (int vertices : sizes) {
        DirectedWeightedGraph graph = makeRandomGraph(vertices, generator);
        DijkstraResult dijkstraResult = graph.dijkstra(0);
        FloydResult floydResult = graph.floydWarshall();
        bool correct = true;
        for (int vertex = 0; vertex < vertices; ++vertex) {
            if (dijkstraResult.distance[vertex] != floydResult.distance[0][vertex]) {
                correct = false;
                break;
            }
        }

        long long dijkstraTime = benchmarkDijkstra(graph, 0, 5);
        long long floydTime = benchmarkFloyd(graph, 5);

        cout << vertices << " | " << dijkstraTime << " | " << floydTime
             << " | " << (correct ? "совпадают" : "не совпадают") << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа №12. Дейкстра и Флойд-Уоршелл\n";

    DirectedWeightedGraph graph(6);
    const vector<tuple<int, int, int>> edges = {
        {0, 1, 4}, {0, 2, 2}, {1, 2, 1}, {1, 3, 5}, {2, 1, 1},
        {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 0, 20}
    };
    for (const auto& edge : edges) {
        graph.addEdge(get<0>(edge), get<1>(edge), get<2>(edge));
    }

    cout << "\n=== Алгоритм Дейкстры ===\n";
    DijkstraResult dijkstraResult = graph.dijkstra(0);
    for (int vertex = 0; vertex < graph.size(); ++vertex) {
        cout << "До вершины " << vertex << ": ";
        if (dijkstraResult.distance[vertex] == INF) {
            cout << "нет пути\n";
        } else {
            cout << dijkstraResult.distance[vertex] << ", путь: ";
            printPath(graph.restoreDijkstraPath(0, vertex, dijkstraResult));
            cout << '\n';
        }
    }

    cout << "\n=== Алгоритм Флойда-Уоршелла ===\n";
    FloydResult floydResult = graph.floydWarshall();
    cout << "Матрица кратчайших расстояний:\n";
    for (const vector<int>& row : floydResult.distance) {
        for (int distance : row) {
            if (distance == INF) cout << setw(6) << "INF";
            else cout << setw(6) << distance;
        }
        cout << '\n';
    }
    cout << "Кратчайшие пути:\n";
    for (int from = 0; from < graph.size(); ++from) {
        for (int to = 0; to < graph.size(); ++to) {
            if (from == to || floydResult.distance[from][to] == INF) continue;
            cout << from << " -> " << to << " (" << floydResult.distance[from][to] << "): ";
            printPath(graph.restoreFloydPath(from, to, floydResult.next));
            cout << '\n';
        }
    }
    cout << "Отрицательный цикл: " << (floydResult.hasNegativeCycle ? "обнаружен" : "не обнаружен") << '\n';

    compareAlgorithms();
    return 0;
}
