#ifndef CHAINING_HPP
#define CHAINING_HPP

#include <print>
#include <cstddef>
#include <array>
#include <forward_list>
#include <algorithm>
#include <iterator>
#include <type_traits>
#include <string>
#include <ranges>

template <typename Key, typename Value>
class Pair
{
  public:
  Key key{};
  Value value{};
  Pair(Key k, Value v) : key(k), value(v) {}
};

template <typename Key, typename Value>
class HashTable
{
private:
  static constexpr std::size_t table_size{10};
  std::array<std::forward_list<Pair<Key, Value>>, 10> List;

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

public:
  HashTable() = default;
  HashTable &operator=(const HashTable &) = delete;
  HashTable(const HashTable&) = delete;
  HashTable(HashTable &&) = delete;
  HashTable &operator=(HashTable &&) = delete;

  void insert(const Key &key, const Value &value)
  {
    std::size_t index = GetHash(key);
    List.at(index).push_front({key, value});
    // sort based on keys
    auto SortPred = [](Pair<Key, Value> a, Pair<Key, Value> b)
    { return a.key < b.key; };

    List.at(index).sort(SortPred);
  }

  void delete_fn(const Key key, const Value value)
  {
    std::size_t index = GetHash(key);
    auto DeletePred = [key, value](Pair<Key, Value> p)
    {
      return p.key == key && p.value == value;
    };

    List.at(index).remove_if(DeletePred);
  }

  void search(const Key key, const Value value)
  {
    std::size_t index = GetHash(key);
    auto IsEq = [key, value](Pair<Key, Value> p)
    {
      return p.key == key && p.value == value;
    };
    auto itr = std::ranges::find_if(List.at(index), IsEq);
    std::println("({}:{}) at {}", key, value, std::distance(List.at(index).begin(), itr));
  }

  void print() const
  {
    std::println("HashMap : ");
    std::size_t i{0};
    for (auto row : List)
    {
      std::print("Row {} : ", i);\
      for(auto elem : row){
        std::print("({}:{})\t",elem.key, elem.value);
      }
      std::println();
      i++;
    }
  }
};

#endif