#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <print>
#include <queue>

#ifndef TWOTHREEFOUR_H
#define TWOTHREEFOUR_H

template <std::totally_ordered T> class Node {
  public:
  std::size_t key_count { 0 };
  std::size_t children_count { 0 };
  std::array<T, 4> keys { };
  std::array<Node<T>*, 5> children { };
};

template <std::totally_ordered T> class TwoThreeFour {
  private:
  Node<T>* root_node = nullptr;
  void FreeAllocatedMemory()
  {
    if (!root_node) {
      return;
    }

    std::queue<Node<T>*> deletion_queue;
    deletion_queue.push(root_node);

    while (!deletion_queue.empty()) {
      std::size_t children_left { deletion_queue.size() };
      while (children_left != 0) {
        Node<T>* front_node = deletion_queue.front();
        for (std::size_t i { 0 }; i <= front_node->key_count; i++) {
          if (front_node->children[i]) {
            deletion_queue.push(front_node->children[i]);
          }
        }
        deletion_queue.pop();
        delete front_node;
        children_left--;
      }
    }
    root_node = nullptr;
  }

  void ShiftKeysArrForward(std::array<T, 4>& arr, std::size_t start, std::size_t end)
  {
    for (std::size_t i { end }; i > start; i--) {
      arr[i] = arr[i - 1];
    }
  }

  void ShiftChildArrForward(std::array<Node<T>*, 5>& arr, std::size_t start, std::size_t end)
  {
    for (std::size_t i { end }; i > start; i--) {
      arr[i] = arr[i - 1];
    }
  }

  void ShiftKeysArrBackwards(std::array<T, 4>& arr, std::size_t start, std::size_t end)
  {
    for (std::size_t i { start }; i != end; i++) {
      arr[i] = arr[i + 1];
    }
  }

  void ShiftChildArrBackwards(std::array<Node<T>*, 5>& arr, std::size_t start, std::size_t end)
  {
    for (std::size_t i { start }; i < end; i++) {
      if (arr[i + 1]) {
        arr[i] = arr[i + 1];
      }
    }
  }

  Node<T>* GetSmallestInRightSubtree(Node<T>* node) const
  {
    Node<T>* valid_parent_node = node;
    while (valid_parent_node->children[0]) {
      valid_parent_node = valid_parent_node->children[0];
    }
    return valid_parent_node;
  }

  Node<T>* GetGreatestInLeftSubtree(Node<T>* node) const
  {
    Node<T>* valid_parent_node = node;
    while (valid_parent_node->children[valid_parent_node->key_count]) {
      valid_parent_node = valid_parent_node->children[valid_parent_node->key_count];
    }
    return valid_parent_node;
  }

  std::size_t GetChildCount(Node<T>* node)
  {
    std::size_t child_count { 0 };
    for (std::size_t i { 0 }; i <= node->key_count; i++) {
      if (node->children[i]) {
        child_count++;
      }
    }
    return child_count;
  }

  bool IsLeaf(Node<T>* node)
  {
    node->children_count = GetChildCount(node);
    return node->children_count == 0;
  }

  bool ValidateKeyOccupancy(Node<T>* node)
  {
    if (node->key_count >= 1) {
      for (std::size_t i { 0 }; i <= node->key_count; i++) {
        if (node->children[i] && node->children[i]->key_count == 0) {
          return false;
        }
      }
      return true;
    }
    return false;
  }

  bool IsBalanced(Node<T>* node)
  {
    if (!node) {
      return false;
    }

    if (IsLeaf(node)) {
      return true;
    }

    bool has_minimum_keys = ValidateKeyOccupancy(node);
    bool structurally_valid { has_minimum_keys && node->children_count == (node->key_count + 1) };
    bool occupancy_valid { (2 <= node->children_count) && (node->children_count <= 4) };
    return structurally_valid && occupancy_valid;
  }

  Node<T>* FindSuitableLender(Node<T>* node, std::size_t pos_of_node)
  {
    /*check the eligibility of the nodes*/
    Node<T>* left = (pos_of_node >= 1) ? node->children[pos_of_node - 1] : nullptr;
    Node<T>* right = (pos_of_node < node->key_count) ? node->children[pos_of_node + 1] : nullptr;
    bool left_is_eligible = left && left->key_count > 1;
    bool right_is_eligible = right && right->key_count > 1;

    // Selecting Lender
    // Case 1 : When one of the nodes is eligible
    if (left_is_eligible && !right_is_eligible) {
      return left;
    } else if (right_is_eligible && !left_is_eligible) {
      return right;
    }

    // Case 2 : When both of the nodes are eligible
    if (left_is_eligible && right_is_eligible) {
      if (left->key_count == right->key_count) {
        return left;
      }
      return left->key_count > right->key_count ? left : right;
    }
    return nullptr;
  }

  Node<T>* FindMergerNode(Node<T>* node, std::size_t pos_of_node)
  {
    Node<T>* left = (pos_of_node >= 1) ? node->children[pos_of_node - 1] : nullptr;
    Node<T>* right = (pos_of_node < node->key_count) ? node->children[pos_of_node + 1] : nullptr;
    bool left_is_eligible = left && left->key_count == 1;
    bool right_is_eligible = right && right->key_count == 1;

    if (left_is_eligible && right_is_eligible) {
      return left;
    }

    if (left_is_eligible && !right_is_eligible) {
      return left;
    } else if (!left_is_eligible && right_is_eligible) {
      return right;
    }
    return nullptr;
  }

  Node<T>* MergeLeft(Node<T>* node, Node<T>* merger_node, std::size_t pos_of_node, T replacement_key)
  {
    merger_node->keys[merger_node->key_count++] = replacement_key;
    if (node->children[pos_of_node] && node->children[pos_of_node]->key_count == 0) {
      Node<T>* left_child = node->children[pos_of_node]->children[0];
      Node<T>* right_child = node->children[pos_of_node]->children[1];
      merger_node->children[merger_node->key_count] = left_child ? left_child : right_child;
      merger_node->children_count++;
      delete node->children[pos_of_node];
    }
    node->children[pos_of_node] = merger_node;
    ShiftKeysArrBackwards(node->keys, pos_of_node - 1, node->key_count);
    ShiftChildArrBackwards(node->children, pos_of_node - 1, node->key_count);
    node->key_count--;
    if (node == root_node && root_node->key_count == 0) {
      delete node;
      node = nullptr;
      return merger_node;
    }
    return node;
  }

  Node<T>* MergeRight(Node<T>* node, Node<T>* merger_node, std::size_t pos_of_node, T replacement_key)
  {
    ShiftKeysArrForward(merger_node->keys, 0, merger_node->key_count);
    merger_node->keys[0] = replacement_key;
    merger_node->key_count++;
    ShiftChildArrForward(merger_node->children, 0, merger_node->key_count);
    // child assigning logic is missing
    if (node->children[pos_of_node] && node->children[pos_of_node]->key_count == 0) {
      Node<T>* left_child = node->children[pos_of_node]->children[0];
      Node<T>* right_child = node->children[pos_of_node]->children[1];
      merger_node->children[0] = left_child ? left_child : right_child;
      delete node->children[pos_of_node];
      node->children[pos_of_node] = nullptr;
    }
    ShiftKeysArrBackwards(node->keys, pos_of_node, node->key_count);
    ShiftChildArrBackwards(node->children, pos_of_node, node->key_count);
    node->key_count--;
    if (node == root_node && root_node->key_count == 0) {
      delete node;
      node = nullptr;
      return merger_node;
    }
    node->children[pos_of_node] = merger_node;
    return node;
  }

  Node<T>* BorrowFromLeft(Node<T>* node, Node<T>* lender_node, std::size_t pos_of_node, T replacement_key)
  {
    ShiftKeysArrForward(node->children[pos_of_node]->keys, 0, node->children[pos_of_node]->key_count);
    ShiftChildArrForward(node->children[pos_of_node]->children, 0, node->children[pos_of_node]->key_count);
    node->children[pos_of_node]->keys[0] = replacement_key;
    node->children[pos_of_node]->key_count++;
    node->keys[pos_of_node - 1] = lender_node->keys[lender_node->key_count - 1];
    node->children[pos_of_node]->children[0] = lender_node->children[lender_node->key_count];
    ShiftKeysArrBackwards(lender_node->keys, lender_node->key_count - 1, lender_node->key_count);
    ShiftChildArrBackwards(lender_node->children, lender_node->key_count, lender_node->key_count);
    lender_node->key_count--;
    node->children[pos_of_node - 1] = lender_node;
    return node;
  }

  Node<T>* BorrowFromRight(Node<T>* node, Node<T>* lender_node, std::size_t pos_of_node, T replacement_key)
  {
    node->children[pos_of_node]->keys[node->children[pos_of_node]->key_count++] = replacement_key;
    node->keys[pos_of_node] = lender_node->keys[0];
    node->children[pos_of_node]->children[node->children[pos_of_node]->key_count] = lender_node->children[0];
    ShiftKeysArrBackwards(lender_node->keys, 0, lender_node->key_count);
    ShiftChildArrBackwards(lender_node->children, 0, lender_node->key_count);
    lender_node->key_count--;
    node->children[pos_of_node + 1] = lender_node;
    return node;
  }

  Node<T>* BalanceIfNeeded(Node<T>* node)
  {
    if (!node) {
      return node;
    }

    node->children_count = GetChildCount(node);
    if (IsBalanced(node)) {
      return node;
    }

    std::size_t i { 0 };
    while (i <= node->key_count) {
      if (!IsBalanced(node->children[i]) || node->children[i]->key_count == 0) {
        Node<T>* lender_node = FindSuitableLender(node, i);
        bool in_range = i >= 1 && i <= node->key_count;
        T replacement_key { 0 };
        if (lender_node) {
          replacement_key = in_range && lender_node == node->children[i - 1] ? node->keys[i - 1] : node->keys[i];
        }
        bool can_borrow = lender_node && lender_node->key_count > 1;
        if (can_borrow) {
          if (!node->children[i]) {
            node->children[i] = new Node<T>();
          }
          if (replacement_key > lender_node->keys[0]) {
            return BorrowFromLeft(node, lender_node, i, replacement_key);
          }
          return BorrowFromRight(node, lender_node, i, replacement_key);
        }
        // merge cases go here
        Node<T>* merger_node = FindMergerNode(node, i);
        replacement_key = in_range && merger_node == node->children[i - 1] ? node->keys[i - 1] : node->keys[i];
        if (replacement_key > merger_node->keys[0]) {
          return MergeLeft(node, merger_node, i, replacement_key);
        }
        return MergeRight(node, merger_node, i, replacement_key);
      }
      i++;
    }
    return node;
  }

  void RepairIfNeeded(Node<T>* parent_node, std::size_t id)
  {
    if (!parent_node->children[id] || (parent_node->children[id])->key_count < 4) {
      return;
    }

    Node<T>* splitted_node = split_node(parent_node->children[id]);
    if (splitted_node->keys[0] > parent_node->keys[parent_node->key_count - 1]) {
      parent_node->keys[parent_node->key_count] = splitted_node->keys[0];
      parent_node->children[parent_node->key_count++] = splitted_node->children[0];
      parent_node->children[parent_node->key_count] = splitted_node->children[1];
    } else {
      std::size_t i { 0 };
      for (; splitted_node->keys[0] > parent_node->keys[i]; i++) { }
      ShiftKeysArrForward(parent_node->keys, i, parent_node->key_count);
      parent_node->keys[i] = splitted_node->keys[0];
      parent_node->key_count++;
      ShiftChildArrForward(parent_node->children, i, parent_node->key_count);
      parent_node->children[i++] = splitted_node->children[0];
      parent_node->children[i] = splitted_node->children[1];
    }
    delete splitted_node;
  }

  Node<T>* split_node(Node<T>* node)
  {
    constexpr std::size_t mid { 1 };
    Node<T>* new_subroot = new Node<T>();
    Node<T>* right_child = new Node<T>();
    new_subroot->keys[new_subroot->key_count++] = node->keys[mid];

    right_child->keys[0] = node->keys[mid + 1];
    right_child->keys[1] = node->keys[mid + 2];

    std::size_t j { 0 };
    for (std::size_t i { mid + 1 }; i <= node->key_count; i++) {
      if (node->children[i]) {
        right_child->children[j++] = node->children[i];
      } else
        continue;
    }

    right_child->key_count = 2;
    node->key_count = 1;

    new_subroot->children[0] = node;
    new_subroot->children[1] = right_child;

    return new_subroot;
  }

  Node<T>* InsertIntoSubtree(Node<T>* node, const T& value)
  {
    assert(node && node->key_count <= 3);
    std::size_t i { 0 };
    while (i <= node->key_count) {
      if (value == node->keys[i]) {
        return node;
      }
      if (value < node->keys[i]) {
        if (node->children[i]) {
          node->children[i] = InsertIntoSubtree(node->children[i], value);
          RepairIfNeeded(node, i);
          return node;
        }
        ShiftKeysArrForward(node->keys, i, node->key_count);
        ShiftChildArrForward(node->children, i, node->key_count);
        node->keys[i] = value;
        node->key_count++;
        return node;
      }
      if (value > node->keys[i]) {
        if (i == node->key_count) {
          if (node->children[i]) {
            node->children[i] = InsertIntoSubtree(node->children[i], value);
            RepairIfNeeded(node, i);
            return node;
          }
          node->keys[node->key_count++] = value;
          return node;
        }
        i++;
      }
    }
    return node;
  }

  Node<T>* DeleteFromSubtree(Node<T>* node, const T& value)
  {
    if (!node) {
      std::println("{} Not Found", value);
      return node;
    }
    std::size_t i { 0 };
    while (i <= node->key_count) {
      if (i == node->key_count || value < node->keys[i]) {
        if (node->children[i]) {
          node->children[i] = BalanceIfNeeded(DeleteFromSubtree(node->children[i], value));
        }
        return BalanceIfNeeded(node);
      }

      if (node->keys[i] == value) {
        const bool left_child = node->children[i];
        const bool right_child = node->children[i + 1];

        const bool is_leaf = !left_child && !right_child;
        const bool has_multiple_children = left_child && right_child;
        const bool has_single_child = (!left_child && right_child) || (left_child && !right_child);

        if (is_leaf) {
          if (node->key_count == 1) {
            node->key_count--;
            delete node;
            node = nullptr;
            return node;
          }
          ShiftKeysArrBackwards(node->keys, i, node->key_count);
          ShiftChildArrBackwards(node->children, i, node->key_count);
          node->key_count--;
          return node;
        }

        if (has_single_child) {
          Node<T>* exisiting_node = (node->children[i]) ? node->children[i] : node->children[i + 1];
          if (right_child) {
            Node<T>* min = GetSmallestInRightSubtree(exisiting_node);
            node->keys[i] = min->keys[0];
            node->children[i + 1] = DeleteFromSubtree(exisiting_node, min->keys[0]);
            return node;
          }
          Node<T>* max = GetGreatestInLeftSubtree(exisiting_node);
          node->keys[i] = max->keys[max->key_count - 1];
          node->children[i] = DeleteFromSubtree(exisiting_node, max->keys[max->key_count - 1]);
          return node;
        }

        if (has_multiple_children) {
          Node<T>* min = GetSmallestInRightSubtree(node->children[i + 1]);
          node->keys[i] = min->keys[0];
          node->children[i + 1] = DeleteFromSubtree(node->children[i + 1], min->keys[0]);
          return node;
        }
      }
      i++;
    }
    return node;
  }

  public:
  TwoThreeFour() = default;
  ~TwoThreeFour() { FreeAllocatedMemory(); }

  TwoThreeFour(const TwoThreeFour&) = delete;
  TwoThreeFour& operator=(const TwoThreeFour&) = delete;

  TwoThreeFour(TwoThreeFour&&) = delete;
  TwoThreeFour& operator=(TwoThreeFour&&) = delete;

  void delete_fn(const T& value)
  {
    if (!root_node) {
      std::println("Nothing to Delete !");
      return;
    }
    root_node = BalanceIfNeeded(DeleteFromSubtree(root_node, value));
  }

  void insert(const T& value)
  {
    if (!root_node) {
      root_node = new Node<T>();
      root_node->keys[root_node->key_count++] = value;
      return;
    }
    root_node = InsertIntoSubtree(root_node, value);
    if (root_node->key_count == 4) {
      root_node = split_node(root_node);
    }
  }

  void print() const
  {
    std::print("2-3-4 Tree : ");
    if (!root_node) {
      std::println("Empty Tree !");
      return;
    }

    std::queue<Node<T>*> printingQueue;
    printingQueue.push(root_node);

    std::size_t i { 0 }, current_window { 0 };
    Node<T>* front_node = printingQueue.front();

    std::println("");
    while (!printingQueue.empty()) {
      std::print("[");
      std::size_t active_window = printingQueue.size();
      while (current_window != active_window) {
        if (front_node->children[i]) {
          printingQueue.push(front_node->children[i]);
        }
        if (i == front_node->key_count) {
          i = 0;
          std::print("]   ");
          printingQueue.pop();
          current_window++;
          if (current_window == active_window) {
            std::println();
            current_window = 0;
            active_window = printingQueue.size();
          }
          if (printingQueue.size() > 0) {
            front_node = printingQueue.front();
            std::print("[");
            continue;
          } else
            break;
        }
        std::print("{} ", front_node->keys[i]);
        i++;
      }
    }
  }
};

#endif
