#include "TreeComparison.h"
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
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

// Возвращаем высоту поддерева.
int SearchTree::height(int node) const { return node == -1 ? 0 : nodes[node].height; }

// Обновляем высоту узла.
void SearchTree::updateHeight(int node) {
    nodes[node].height = 1 + std::max(height(nodes[node].left), height(nodes[node].right));
}

// Считаем разницу высот левой и правой ветвей.
int SearchTree::balance(int node) const {
    return height(nodes[node].left) - height(nodes[node].right);
}

// Поворачиваем поддерево влево.
int SearchTree::rotateLeft(int node) {
    int top = nodes[node].right;
    nodes[node].right = nodes[top].left;
    nodes[top].left = node;
    updateHeight(node);
    updateHeight(top);
    return top;
}

// Поворачиваем поддерево вправо.
int SearchTree::rotateRight(int node) {
    int top = nodes[node].left;
    nodes[node].left = nodes[top].right;
    nodes[top].right = node;
    updateHeight(node);
    updateHeight(top);
    return top;
}

// Восстанавливаем баланс дерева после вставки или удаления.
int SearchTree::rebalance(int node) {
    updateHeight(node);
    if (balance(node) > 1) {
        int left = nodes[node].left;
        if (balance(left) < 0) nodes[node].left = rotateLeft(left);
        return rotateRight(node);
    }
    if (balance(node) < -1) {
        int right = nodes[node].right;
        if (balance(right) > 0) nodes[node].right = rotateRight(right);
        return rotateLeft(node);
    }
    return node;
}

// Вставляем ключ с балансировкой дерева.
int SearchTree::insertAvl(int node, int key) {
    if (node == -1) return addNode(key);
    if (key < nodes[node].key) nodes[node].left = insertAvl(nodes[node].left, key);
    else if (key > nodes[node].key) nodes[node].right = insertAvl(nodes[node].right, key);
    else return node;
    return rebalance(node);
}

// Создаём узел и возвращаем его индекс.
int SearchTree::addNode(int key) {
    if (!freeNodes.empty()) {
        int index = freeNodes.back();
        freeNodes.pop_back();
        nodes[index] = Node{key};
        return index;
    }
    nodes.push_back({key});
    return static_cast<int>(nodes.size()) - 1;
}

// Удаляем ключ из поддерева AVL.
int SearchTree::eraseAvl(int node, int key) {
    if (node == -1) return -1;
    if (key < nodes[node].key) {
        nodes[node].left = eraseAvl(nodes[node].left, key);
    } else if (key > nodes[node].key) {
        nodes[node].right = eraseAvl(nodes[node].right, key);
    } else {
        int left = nodes[node].left, right = nodes[node].right;
        if (left == -1 || right == -1) {
            freeNodes.push_back(node);
            return left == -1 ? right : left;
        }
        int successor = right;
        while (nodes[successor].left != -1) successor = nodes[successor].left;
        int replacement = nodes[successor].key;
        nodes[node].right = eraseAvl(right, replacement);
        nodes[node].key = replacement;
    }
    return rebalance(node);
}

// Вставляем ключ в обычное дерево поиска.
void SearchTree::insertBst(int key) {
    if (root == -1) {
        root = addNode(key);
        return;
    }
    int current = root;
    while (key != nodes[current].key) {
        bool left = key < nodes[current].key;
        int next = left ? nodes[current].left : nodes[current].right;
        if (next == -1) {
            next = addNode(key);
            if (left) nodes[current].left = next;
            else nodes[current].right = next;
            return;
        }
        current = next;
    }
}

// Создаём обычное дерево поиска или AVL-дерево.
SearchTree::SearchTree(bool avl) : balanceTree(avl) {}

// Вставляем ключ в дерево.
void SearchTree::insert(int key) {
    if (balanceTree) root = insertAvl(root, key);
    else insertBst(key);
}

// Проверяем, есть ли ключ в дереве.
bool SearchTree::contains(int key) const {
    int node = root;
    while (node != -1 && nodes[node].key != key) {
        node = key < nodes[node].key ? nodes[node].left : nodes[node].right;
    }
    return node != -1;
}

// Возвращаем наибольший ключ.
std::optional<int> SearchTree::maximum() const {
    if (root == -1) return std::nullopt;
    int node = root;
    while (nodes[node].right != -1) node = nodes[node].right;
    return nodes[node].key;
}

// Удаляем ключ из AVL-дерева.
void SearchTree::removeFromAvl(int key) {
    if (balanceTree) root = eraseAvl(root, key);
}

// Возвращаем высоту AVL-дерева.
int SearchTree::avlHeight() const { return height(root); }

// Считаем миллисекунды для вставки и для одного и того же набора запросов.
void measure(bool avl, const std::vector<int>& keys, const std::vector<int>& queries) {
    SearchTree tree(avl);
    auto start = std::chrono::steady_clock::now();
    for (int key : keys) tree.insert(key);
    auto inserted = std::chrono::steady_clock::now();
    int found = 0;
    for (int key : queries) found += tree.contains(key);
    auto end = std::chrono::steady_clock::now();
    using Ms = std::chrono::duration<double, std::milli>;
    std::cout << " | " << Ms(inserted - start).count() << " | " << Ms(end - inserted).count();
    if (found != static_cast<int>(queries.size()) / 2) throw std::logic_error("Ошибка поиска");
}

// Сравнивает время вставки и поиска в обычном дереве и в AVL.
void compareTrees() {
    std::mt19937 random(10);
    std::cout << "N | Данные | Вставка BST, мс | Поиск BST, мс | Вставка AVL, мс | Поиск AVL, мс\n";
    for (int size : {1000, 5000, 10000}) {
        std::vector<int> sorted(size);
        for (int i = 0; i < size; ++i) sorted[i] = i * 2;
        auto shuffled = sorted;
        std::shuffle(shuffled.begin(), shuffled.end(), random);
        std::vector<int> queries(size * 2);
        std::iota(queries.begin(), queries.end(), 0);
        std::shuffle(queries.begin(), queries.end(), random);
        for (bool ordered : {false, true}) {
            const auto& keys = ordered ? sorted : shuffled;
            std::cout << size << " | " << (ordered ? "отсортированные" : "случайные");
            measure(false, keys, queries);
            measure(true, keys, queries);
            std::cout << '\n';
        }
    }
}
