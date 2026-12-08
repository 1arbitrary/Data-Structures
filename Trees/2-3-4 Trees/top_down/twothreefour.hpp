#ifndef TWOTHREEFOUR_HPP

#include <array>
#include <cassert>
#include <compare>
#include <concepts>
#include <print>
#include <queue>

template <typename T>
  requires std::totally_ordered<T>
struct Node {
  private:
  static constexpr std::size_t keys_arr_size = 3;

  public:
  std::size_t key_count = 0;
  std::size_t children_count = 0;
  std::array<T, keys_arr_size> keys { };
  std::array<Node<T>*, keys_arr_size + 1> children { };
};

template <typename T>
  requires std::totally_ordered<T>
struct TwoThreeFour {
  private:
  using Size = std::size_t;
  Node<T>* root_node = nullptr;

  void FreeAllocatedSubtree(Node<T>* node)
  {
    if (node == nullptr) {
      return;
    }

    Size i { 0 };
    while (i <= node->key_count) {
      bool can_descend = node->children[i];
      if (can_descend) {
        FreeAllocatedSubtree(node->children[i]);
        node->children[i] = nullptr;
      }
      if (i == node->key_count) {
        delete node;
        node = nullptr;
        return;
      }
      i++;
    }
  }

  void Free_Allocated_Memory()
  {
    FreeAllocatedSubtree(root_node);
    root_node = nullptr;
  }

  void ShiftKeysArrForward(std::array<T, 3>& arr, Size begin, Size end)
  {
    for (Size i { end }; begin < i; i--) {
      arr[i] = arr[i - 1];
    }
  }

  void ShiftKeysArrBackwards(std::array<T, 3>& arr, Size begin, Size end)
  {
    for (Size i { begin }; i < (end - 1); i++) {
      arr[i] = arr[i + 1];
    }
  }

  void ShiftChildrenArrForward(std::array<Node<T>*, 4>& arr, Size begin, Size end)
  {
    for (Size i { end }; begin < i; i--) {
      arr[i] = arr[i - 1];
    }
  }

  void ShiftChildrenArrBackwards(std::array<Node<T>*, 4>& arr, Size begin, Size end)
  {
    for (Size i { begin }; i < end; i++) {
      if (arr[i + 1]) {
        arr[i] = arr[i + 1];
      }
    }
  }

  Node<T>* SplitNode(Node<T>* left_node)
  {
    Node<T>* subtree_root = new Node<T>();
    Node<T>* right_node = new Node<T>();

    right_node->children[0] = left_node->children[2];
    right_node->children[1] = left_node->children[3];

    left_node->children[2] = nullptr;
    left_node->children[3] = nullptr;

    right_node->keys[right_node->key_count++] = left_node->keys[--left_node->key_count];
    subtree_root->keys[subtree_root->key_count++] = left_node->keys[--left_node->key_count];

    subtree_root->children[0] = left_node;
    subtree_root->children[1] = right_node;

    return subtree_root;
  }

  bool IsLeafNode(Node<T>* node)
  {
    Size i { 0 };

    while (i <= node->key_count) {
      bool can_descend = node->children[i];
      if (can_descend) {
        return false;
      }
      i++;
    }
    return true;
  }

  Node<T>* FindSmallestNodeParent(Node<T>* node, Size& idx)
  {
    Node<T>* sm_nd_prt = node;
    if (!(sm_nd_prt->children[idx]->children[0])) {
      return sm_nd_prt;
    }

    sm_nd_prt = sm_nd_prt->children[idx];
    idx = 0;
    while ((sm_nd_prt->children[idx])->children[0]) {
      sm_nd_prt = sm_nd_prt->children[0];
    }
    return sm_nd_prt;
  }

  Node<T>* FindGreatestNodeParent(Node<T>* node, std::size_t& idx)
  {
    Node<T>* current_node = node;
    if (!(current_node->children[idx])->children[current_node->children[idx]->key_count - 1]) {
      return current_node;
    }

    while (current_node->children[idx]) {
      if ((current_node->children[idx])->children[current_node->children[idx]->key_count]) {
        current_node = current_node->children[idx];
        idx = current_node->key_count;
      } else
        break;
    }
    return current_node;
  }

  std::size_t GetExistingChildIdx(std::array<Node<T>*, 4>& arr, std::size_t idx)
  {
    if ((arr[idx]) && !(arr[idx + 1])) {
      return idx;
    }
    return ++idx;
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

  bool ValidateKeyOccupancy(Node<T>* node)
  {
    if (node->key_count >= 2) {
      return true;
    }
    return false;
  }

  bool IsSafeToDescend(Node<T>* node, std::size_t idx_of_child)
  {
    return node->children[idx_of_child] && node->children[idx_of_child]->key_count >= 2;
  }

  bool IsBalanced(Node<T>* node)
  {
    if (!node) {
      return false;
    }

    if (GetChildCount(node) == 0) {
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

  Node<T>* Merge(Node<T>* node, std::size_t& pos_of_node)
  {
    Node<T>* left_node = nullptr;
    Node<T>* right_node = nullptr;
    T higher_key { 0 };

    if (pos_of_node == 0) {
      higher_key = node->keys[0];
      left_node = node->children[pos_of_node];
      right_node = node->children[pos_of_node + 1];
    } else {
      higher_key = node->keys[pos_of_node - 1];
      left_node = node->children[pos_of_node - 1];
      right_node = node->children[pos_of_node];
    }

    left_node->keys[left_node->key_count++] = higher_key;
    left_node->children[left_node->key_count] = right_node->children[0];
    left_node->keys[left_node->key_count++] = right_node->keys[0];
    left_node->children[left_node->key_count] = right_node->children[1];

    delete right_node;
    right_node = nullptr;

    if (left_node == node->children[pos_of_node]) {
      node->children[pos_of_node] = left_node;
      node->children[pos_of_node + 1] = right_node;
      ShiftKeysArrBackwards(node->keys, pos_of_node, node->key_count);
      ShiftChildrenArrBackwards(node->children, pos_of_node, node->key_count);
      node->key_count--;
      node->children_count--;
    } else {
      node->children[pos_of_node - 1] = left_node;
      node->children[pos_of_node] = right_node;
      ShiftKeysArrBackwards(node->keys, pos_of_node - 1, node->key_count);
      ShiftChildrenArrBackwards(node->children, pos_of_node - 1, node->key_count);
      node->key_count--;
      node->children_count--;
      pos_of_node--;
    }

    if (node == root_node && node->key_count == 0) {
      delete node;
      node = nullptr;
      pos_of_node = 0;
      return left_node;
    }
    return node;
  }

  Node<T>* BorrowFromLeft(Node<T>* node, Node<T>* lender_node, std::size_t pos_of_node, T replacement_key)
  {
    ShiftKeysArrForward(node->children[pos_of_node]->keys, 0, node->children[pos_of_node]->key_count);
    node->children[pos_of_node]->keys[0] = replacement_key;
    node->children[pos_of_node]->key_count++;
    ShiftChildrenArrForward(node->children[pos_of_node]->children, 0, node->children[pos_of_node]->key_count);
    node->keys[pos_of_node - 1] = lender_node->keys[lender_node->key_count - 1];
    node->children[pos_of_node]->children[0] = lender_node->children[lender_node->key_count];
    ShiftKeysArrBackwards(lender_node->keys, lender_node->key_count - 1, lender_node->key_count);
    ShiftChildrenArrBackwards(lender_node->children, lender_node->key_count, lender_node->key_count);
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
    ShiftChildrenArrBackwards(lender_node->children, 0, lender_node->key_count);
    lender_node->key_count--;
    node->children[pos_of_node + 1] = lender_node;
    return node;
  }

  Node<T>* BalanceIfNeeded(Node<T>* node, std::size_t& i)
  {
    if (!node) {
      return node;
    }

    node->children_count = GetChildCount(node);
    if (!IsBalanced(node->children[i]) || node->children[i]->key_count == 1) {
      Node<T>* lender_node = FindSuitableLender(node, i);
      bool in_range = i >= 1 && i <= node->key_count;
      bool can_borrow { false };
      if (lender_node) {
        T replacement_key = in_range && lender_node == node->children[i - 1] ? node->keys[i - 1] : node->keys[i];
        can_borrow = lender_node->key_count >= 2;
        if (can_borrow) {
          if (replacement_key > lender_node->keys[0]) {
            return BorrowFromLeft(node, lender_node, i, replacement_key);
          }
          return BorrowFromRight(node, lender_node, i, replacement_key);
        }
      }
      // merge cases
      return Merge(node, i);
    }
    return node;
  }

  Node<T>* DeleteFromSubtree(Node<T>* node, const T& value)
  {
    assert(node);
    std::size_t i { 0 };
    while (i <= node->key_count) {
      if (value > node->keys[i]) {
        i++;
      }

      if (i == node->key_count || value < node->keys[i]) {
        if (!IsSafeToDescend(node, i)) {
          Node<T>* node_before_balance = node;
          node = BalanceIfNeeded(node, i);
          if (node_before_balance != node) {
            continue;
          }
        }
        node->children[i] = DeleteFromSubtree(node->children[i], value);
        return node;
      }

      if (value == node->keys[i]) {
        if (IsLeafNode(node)) {
          if (node->key_count > 1) {
            ShiftKeysArrBackwards(node->keys, i, node->key_count);
            node->key_count--;
          } else if (node->key_count == 1) {
            delete node;
            node = nullptr;
          }
          return node;
        } else {
          bool leaf_key = (!node->children[i]) && (!node->children[i + 1]);
          bool single_child
              = (node->children[i] && !node->children[i + 1]) || (!node->children[i] && node->children[i + 1]);
          bool multiple_children = node->children[i] && node->children[i + 1];

          if (leaf_key) {
            ShiftKeysArrBackwards(node->keys, i, node->key_count);
            ShiftChildrenArrBackwards(node->children, i, node->key_count);
            node->key_count--;
            return node;
          }

          if (single_child) {
            std::size_t j { GetExistingChildIdx(node->children, i) };
            int replacement_idx = 0;
            if (value > node->children[j]->keys[0]) {
              Node<T>* max = FindGreatestNodeParent(node, j);
              replacement_idx = max->children[j]->key_count - 1;
              if (!IsSafeToDescend(max, j)) {
                max = BalanceIfNeeded(max, j);
                if(!max->children[j]){ return max; }
                max->children[j] = DeleteFromSubtree(max->children[j], value);
              } else {
                node->keys[i] = max->children[j]->keys[replacement_idx];
                max->children[j] = DeleteFromSubtree(max->children[j], max->children[j]->keys[replacement_idx]);
              }
            } else {
              Node<T>* min = FindSmallestNodeParent(node, j);
              if (!IsSafeToDescend(min, j)) {
                min = BalanceIfNeeded(min, j);
                if(!min->children[j]){return min;}
                min->children[j] = DeleteFromSubtree(min->children[j], value);
              } else {
                node->keys[i] = min->children[j]->keys[0];
                min->children[j] = DeleteFromSubtree(min->children[j], min->children[j]->keys[0]);
              }
            }
            return node;
          } else if (multiple_children) {
            Size j = i + 1;
            Node<T>* min = FindSmallestNodeParent(node, j);
            if (!IsSafeToDescend(min, j)) {
              min = BalanceIfNeeded(min, j);
              if (!min->children[j]) {
                return min;
              }
              min->children[j] = DeleteFromSubtree(min->children[j], value);
            } else {
              node->keys[i] = (min->children[j])->keys[0];
              min->children[j] = DeleteFromSubtree(min->children[j], min->children[j]->keys[0]);
            }
            return node;
          }
        }
      }
    }
    return node;
  }

  Node<T>* RepairNode(Node<T>* node, const T& value, Size& i)
  {
    Node<T>* splitted_node = SplitNode(node->children[i]);
    ShiftKeysArrForward(node->keys, i, node->key_count);

    node->keys[i] = splitted_node->keys[0];
    node->key_count++;

    ShiftChildrenArrForward(node->children, i, node->key_count);
    node->children[i] = splitted_node->children[0];
    node->children[i + 1] = splitted_node->children[1];

    delete splitted_node;
    splitted_node = nullptr;

    i = 0;
    while ((i < node->key_count) && value > node->keys[i]) {
      i++;
    }

    return node;
  }

  Node<T>* InsertIntoSubtree(Node<T>* node, const T& value)
  {
    if (node == root_node && root_node->key_count == 3) {
      return InsertIntoSubtree(SplitNode(node), value);
    }

    Size i { 0 };
    while ((i < node->key_count)) {
      std::strong_ordering cmp = value <=> node->keys[i];
      if (cmp == std::strong_ordering::equal) {
        return node;
      } else if (cmp == std::strong_ordering::greater) {
        i++;
      } else {
        break;
      }
    }

    bool can_descend = node->children[i];
    if (can_descend) {
      bool needs_repair = (node->children[i])->key_count == 3;
      if (needs_repair) {
        Node<T>* repaired_node = RepairNode(node, value, i);
        node->children[i] = InsertIntoSubtree(repaired_node->children[i], value);
      } else {
        node->children[i] = InsertIntoSubtree(node->children[i], value);
      }
      return node;
    }

    if (i == node->key_count) {
      node->keys[node->key_count++] = value;
      return node;
    }

    ShiftKeysArrForward(node->keys, i, node->key_count);
    node->keys[i] = value;
    node->key_count++;
    return node;
  }

  public:
  TwoThreeFour() = default;
  ~TwoThreeFour() { Free_Allocated_Memory(); }

  TwoThreeFour(const TwoThreeFour&) = delete;
  TwoThreeFour& operator=(const TwoThreeFour) = delete;

  TwoThreeFour(TwoThreeFour&&) = delete;
  TwoThreeFour& operator=(TwoThreeFour&&) = delete;

  void Delete(const T& value)
  {
    if (!root_node) {
      return;
    }
    root_node = DeleteFromSubtree(root_node, value);
  }

  void insert(const T& value)
  {
    if (!root_node) {
      root_node = new Node<T>;
      root_node->keys[root_node->key_count++] = value;
      return;
    }
    root_node = InsertIntoSubtree(root_node, value);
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
