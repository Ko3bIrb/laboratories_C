#include "ShortestPaths.h"
#include <iostream>

// Показывает пример с отрицательным ребром, затем сравнивает два алгоритма.
int main() {
    setupConsole();
    showDirectedExample();
    std::cout << '\n';
    return comparePaths() ? 0 : 1;
}
