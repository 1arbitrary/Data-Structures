#include <print>
#include <string>

#include "quadratic.hpp"

int main()
{
    HashTable<int, std::string> hashTable;
    // Insertions
    hashTable.insert(23, "Apple");
    hashTable.insert(43, "Google");
    hashTable.insert(53, "Microsoft");
    hashTable.insert(63, "Amazon");

    hashTable.print();

    // Searches
    std::println("Searches:");
    hashTable.search(23, "Apple");
    hashTable.search(43, "Google");
    hashTable.search(53, "Microsoft");
    hashTable.search(63, "Amazon");
    hashTable.search(0, "");

    // Deletions
    std::println("Deletions:");
    hashTable.delete_fn(23, "Apple");
    hashTable.delete_fn(53, "Microsoft");

    hashTable.print();

    // Searches after deletion
    std::println("Searching Post Deletions:");
    hashTable.search(23, "Apple");
    hashTable.search(43, "Google");
    hashTable.search(53, "Microsoft");
    hashTable.search(63, "Amazon");
    hashTable.search(0, "");

    // Tombstone reuse
    std::println("Tombstone Reuse:");
    hashTable.insert(73, "Nvidia");

    hashTable.search(73, "Nvidia");
    hashTable.search(43, "Google");
    hashTable.search(63, "Amazon");

    hashTable.print();
    return 0;
}