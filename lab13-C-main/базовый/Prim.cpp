#include "Prim.h"
#include <iostream>
#include <queue>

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

// Добавляем дорогу и обновляем общую стоимость.
void Forest::add(Road road) {
    roads.push_back(road);
    cost += road.cost;
}

// Строим минимальный остов алгоритмом Прима.
Forest prim(int size, const std::vector<Road>& roads) {
    std::vector<std::vector<Road>> adjacent(size);
    for (Road road : roads) {
        adjacent[road.from].push_back(road);
        adjacent[road.to].push_back({road.to, road.from, road.cost});
    }
    auto moreExpensive = [](Road a, Road b) { return cheaper(b, a); };
    std::priority_queue<Road, std::vector<Road>, decltype(moreExpensive)> queue(moreExpensive);
    Forest result;
    std::vector<bool> used(size);
    for (int start = 0; start < size; ++start) {
        if (used[start]) continue;
        // Начинаем новую группу городов.
        result.groups.emplace_back();
        queue.push({-1, start, 0});
        while (!queue.empty()) {
            Road road = queue.top();
            queue.pop();
            // Пропускаем дороги, которые создают цикл.
            if (used[road.to]) continue;
            used[road.to] = true;
            result.groups.back().push_back(road.to);
            if (road.from != -1) result.add(road);
            for (Road next : adjacent[road.to]) {
                if (!used[next.to]) queue.push(next);
            }
        }
    }
    return result;
}

// Возвращаем названия городов из примера.
const std::vector<std::string>& exampleCities() {
    static const std::vector<std::string> names{"A", "B", "C", "D", "E", "F"};
    return names;
}

// Возвращаем дороги из примера.
const std::vector<Road>& exampleRoads() {
    static const std::vector<Road> roads{{0,1,4}, {0,2,3}, {1,2,2}, {1,3,2}, {2,4,3}, {3,4,5}, {4,5,5}};
    return roads;
}

// Печатаем дороги, общую стоимость и группы городов.
void printForest(const char* algorithm, const Forest& forest, const std::vector<std::string>& names) {
    std::cout << algorithm << '\n';
    if (forest.groups.size() == 1) std::cout << "Минимальная стоимость: " << forest.cost << '\n';
    else std::cout << "Все города соединить нельзя. Стоимость леса: " << forest.cost << '\n';
    for (Road road : forest.roads) {
        std::cout << names[road.from] << " - " << names[road.to] << " (" << road.cost << ")\n";
    }
    if (forest.groups.size() > 1) {
        for (const auto& group : forest.groups) {
            std::cout << "Компонента:";
            for (int vertex : group) std::cout << ' ' << names[vertex];
            std::cout << '\n';
        }
    }
}
