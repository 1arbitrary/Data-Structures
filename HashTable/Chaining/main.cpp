#include "chaining.hpp"

int main()
{
    HashTable<int, std::string> ht;

    // Insertions
    ht.insert(23, "Apple");
    ht.insert(43, "Google");
    ht.insert(53, "Microsoft");
    ht.insert(63, "Amazon");
    ht.insert(17, "Meta");
    ht.insert(27, "Netflix");
    ht.insert(7, "Tesla");
    ht.insert(99, "Nvidia");
    ht.print();

    // Search
    ht.search(23, "Apple");
    ht.search(43, "Google");
    ht.search(17, "Meta");
    ht.search(100, "Unknown");
    ht.search(23, "Google"); // Existing key, wrong value
    ht.print();

    // Deletions
    ht.delete_fn(43, "Google");
    ht.delete_fn(17, "Meta");
    ht.delete_fn(100, "Unknown");
    ht.print();
    // Verify deleted entries
    ht.search(43, "Google");
    ht.search(17, "Meta");
    ht.print();
    // Verify remaining entries
    ht.search(23, "Apple");
    ht.search(53, "Microsoft");
    ht.search(63, "Amazon");
    ht.search(27, "Netflix");
    ht.search(7, "Tesla");
    ht.search(99, "Nvidia");

    // Verify key exists but value is incorrect
    ht.search(23, "Google");
    ht.print();
    return 0;
}
