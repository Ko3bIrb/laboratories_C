#include "FloydWarshall.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Настраиваем консоль Windows для русского текста.
void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Восстанавливаем путь между двумя вершинами.
std::vector<int> Paths::path(int from, int to) const {
    if (next[from][to] == -1) return {};
    std::vector<int> result{from};
    while (from != to) {
        from = next[from][to];
        result.push_back(from);
    }
    return result;
}

// Находит кратчайшие пути между всеми парами вершин.
Paths floydWarshall(const Graph& graph) {
    int size = static_cast<int>(graph.size());
    Paths result{std::vector<Distances>(size, Distances(size, infinity)),
                 std::vector<std::vector<int>>(size, std::vector<int>(size, -1))};
    auto& distance = result.distance;
    for (int from = 0; from < size; ++from) {
        distance[from][from] = 0;
        result.next[from][from] = from;
        for (auto edge : graph[from]) {
            if (edge.weight < distance[from][edge.to]) {
                distance[from][edge.to] = edge.weight;
                result.next[from][edge.to] = edge.to;
            }
        }
    }
    // Проверяем, можно ли сократить пути.
    for (int middle = 0; middle < size; ++middle) {
        for (int from = 0; from < size; ++from) {
            if (distance[from][middle] == infinity) continue;
            for (int to = 0; to < size; ++to) {
                if (distance[middle][to] == infinity) continue;
                long long candidate = distance[from][middle] + distance[middle][to];
                if (candidate >= distance[from][to]) continue;
                distance[from][to] = candidate;
                result.next[from][to] = result.next[from][middle];
            }
        }
    }
    // Проверяем, есть ли отрицательный цикл.
    for (int vertex = 0; vertex < size; ++vertex) {
        if (distance[vertex][vertex] < 0) throw std::logic_error("Обнаружен отрицательный цикл");
    }
    return result;
}

// Печатаем матрицу расстояний.
static void printMatrix(const Paths& paths) {
    for (const auto& row : paths.distance) {
        for (auto value : row) {
            if (value == infinity) std::cout << std::setw(5) << "INF";
            else std::cout << std::setw(5) << value;
        }
        std::cout << '\n';
    }
}

// Показывает поиск путей в графе с отрицательным ребром.
void showDirectedExample() {
    Graph directed{{{1, 3}, {2, 14}}, {{2, -2}}, {{3, 4}}, {}};
    Paths paths = floydWarshall(directed);
    std::cout << "Матрица ориентированного графа:\n";
    printMatrix(paths);
    std::cout << "Путь 0 -> 3: ";
    for (int vertex : paths.path(0, 3)) std::cout << vertex << ' ';
    std::cout << '\n';
}
