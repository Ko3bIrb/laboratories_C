#pragma once
#include <vector>

using Table = std::vector<std::vector<long long>>;
void printTable(const Table& table);

struct Item { int weight, value; };
// Каждый предмет можно взять один раз.
Table knapsackTable(const std::vector<Item>& items, int capacity);

void setupConsole();
