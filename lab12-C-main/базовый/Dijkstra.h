#pragma once
#include <algorithm>
#include <vector>

// Значение для недостижимой вершины.
constexpr long long infinity = 1'000'000'000'000'000LL;
using Distances = std::vector<long long>;
struct Edge { int to; int weight; };
// Исходящие рёбра каждой вершины.
using Graph = std::vector<std::vector<Edge>>;

// Расстояния и предки для путей из одной вершины.
struct FromStart {
    Distances distance;
    std::vector<int> parent;

    std::vector<int> path(int to) const;
};

FromStart dijkstra(const Graph& graph, int start);

void setupConsole();
