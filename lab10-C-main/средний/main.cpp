#include "Trie.h"
#include <iostream>

// Проверяет вставку, поиск и удаление слов в префиксном дереве.
int main() {
    setupConsole();
    Trie trie;
    for (const char* word : {"car", "cart", "cat"}) trie.insert(word);
    // Проверяем, что после удаления car остаются cart и cat.
    std::cout << std::boolalpha << "После вставки car: " << trie.contains("car")
              << "; ca — целое слово: " << trie.contains("ca") << '\n'
              << "Удаляем car: " << trie.remove("car") << '\n'
              << "Поиск car: " << trie.contains("car")
              << "; cart: " << trie.contains("cart")
              << "; cat: " << trie.contains("cat") << '\n';
}
