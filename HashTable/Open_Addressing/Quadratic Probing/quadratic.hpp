#ifndef QUADRATIC_HPP
#define QUADRATIC_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <print>
#include <string>
#include <type_traits>

template <typename Key, typename Value>
class Pair
{
public:
  Key key{};
  Value value{};
  bool isEmpty{true};
  bool isDeleted{false};
  Pair() {}
  Pair(Key k, Value v, bool occupancy) : key(k), value(v), isEmpty(occupancy) {}
};

template <typename Key, typename Value>
class HashTable
{
private:
  static constexpr std::size_t table_size = 10;
  std::array<Pair<Key, Value>, table_size> Table{};

  bool IsVacant(std::size_t index)
  {
    return Table.at(index).isEmpty == true || Table.at(index).isDeleted ? true : false;
  }

  std::size_t GetHash(const Key key)
  {
    if constexpr (std::is_same_v<Key, std::string>)
    {
      std::size_t hash_val = 0;
      for (char ch : key)
      {
        hash_val = 37 * hash_val + ch; // horner's rule
      }
      return hash_val % table_size;
    }
    else
    {
      return key % table_size;
    }
  }

  std::size_t FindVacantOffset(Key key)
  {
    std::size_t i{0};
    std::size_t current_hash = GetHash(key);
    std::size_t new_index{(current_hash + (i * i)) % table_size};

    while (1)
    {
      if (IsVacant(new_index))
      {
        break;
      };
      i++;
      new_index = (current_hash + (i * i)) % table_size;
    }
    return new_index;
  }

public:
  HashTable() = default;
  HashTable(HashTable &&) = delete;
  HashTable(const HashTable &) = delete;
  HashTable &operator=(HashTable &&) = delete;
  HashTable &operator=(const HashTable &) = delete;

  void insert(const Key &key, const Value &value)
  {
    std::size_t index = GetHash(key);
    if (!IsVacant(index))
    {
      std::size_t new_index = FindVacantOffset(key);
      Table.at(new_index) = {key, value, false};
      Table.at(new_index).isDeleted = false;
      return;
    }
    Table.at(index) = {key, value, false};
    Table.at(index).isDeleted = false;
  }

  void search(Key key, Value value)
  {
    std::size_t i{0};
    std::size_t current_hash = GetHash(key);
    std::size_t new_index{(current_hash + (i * i)) % table_size};

    while (1)
    {
      if (Table.at(new_index).key == key && Table.at(new_index).value == value &&
          !IsVacant(new_index))
      {
        std::println("({}:{}:{}) at {}", Table.at(new_index).key, Table.at(new_index).value,
                     Table.at(new_index).isEmpty, new_index);
        break;
      }

      i++;
      new_index = (current_hash + (i * i)) % table_size;

      if (IsVacant(new_index))
      {
        std::println("({}:{}:{}) doesn't exist", Table.at(new_index).key, Table.at(new_index).value,
                     Table.at(new_index).isEmpty);
        break;
      }
    }
  }

  void delete_fn(Key key, Value value)
  {
    std::size_t i{0};
    std::size_t current_hash = GetHash(key);
    std::size_t new_index{(current_hash + (i * i)) % table_size};

    while (1)
    {
      if (Table.at(new_index).key == key && Table.at(new_index).value == value &&
          !IsVacant(new_index))
      {
        Table.at(new_index).isEmpty = true;
        Table.at(new_index).isDeleted = true;
        break;
      }

      i++;
      new_index = (current_hash + (i * i)) % table_size;

      if (IsVacant(new_index))
      {
        std::println("({}:{}:{}) doesn't exist", Table.at(new_index).key, Table.at(new_index).value,
                     Table.at(new_index).isEmpty);
        break;
      }
    }
  }

  void print()
  {
    if (Table.empty())
    {
      std::println("Empty");
      return;
    }

    std::println("HashMap : ");
    for (auto elem : Table)
    {
      if (!elem.isDeleted)
      {
        std::println("({}:{}:{})", elem.key, elem.value, elem.isEmpty);
      }
    }
  }
};

#endif