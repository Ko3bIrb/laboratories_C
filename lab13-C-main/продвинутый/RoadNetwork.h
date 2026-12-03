#pragma once
#include <numeric>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

int runNetwork();

struct Road { int from, to, cost; };
// Выбранные дороги, общая стоимость и группы связанных городов.
struct Forest {
    std::vector<Road> roads;
    std::vector<std::vector<int>> groups;
    long long cost = 0;

    void add(Road road);
};

// Сравниваем дороги по стоимости, затем по номерам городов.
inline bool cheaper(Road a, Road b) {
    return std::tie(a.cost, a.from, a.to) < std::tie(b.cost, b.from, b.to);
}

const std::vector<std::string>& exampleCities();
const std::vector<Road>& exampleRoads();
void printForest(const char* algorithm, const Forest& forest, const std::vector<std::string>& names);

Forest prim(int size, const std::vector<Road>& roads);

Forest kruskal(int size, std::vector<Road> roads);

// Хранит группы городов, уже соединённых выбранными дорогами.
class DisjointSets {
    std::vector<int> parent, rank;

public:
    explicit DisjointSets(int size);

    int find(int vertex);

    // Возвращает true, если удалось объединить две разные группы.
    bool join(int a, int b);
};

void setupConsole();
