#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "portfolio/algorithms.hpp"
#include "portfolio/data_structures.hpp"

namespace {
int failures = 0;

void check(bool condition, const std::string& message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL: " << message << '\n';
  }
}
}  // namespace

int main() {
  using namespace portfolio;

  check(binary_search_index({1, 3, 3, 8}, 3) == 1, "binary search returns first match");
  check(!binary_search_index({1, 2}, 4), "binary search reports missing target");

  for (auto sorter : {merge_sort, quick_sort, heap_sort}) {
    std::vector<int> values{5, 1, 4, 1, -2};
    sorter(values);
    check(values == std::vector<int>({-2, 1, 1, 4, 5}), "sorting algorithm orders duplicates and negatives");
  }

  BinaryMinHeap<int> heap;
  for (const int value : {5, 2, 8, 1}) heap.push(value);
  check(heap.pop() == 1 && heap.pop() == 2 && heap.top() == 5, "binary heap maintains minimum");

  Trie trie;
  trie.insert("amazon");
  check(trie.contains("amazon") && !trie.contains("ama") && trie.starts_with("ama"), "trie distinguishes words and prefixes");

  DisjointSet sets(5);
  sets.unite(0, 1);
  sets.unite(3, 4);
  check(sets.find(0) == sets.find(1) && sets.components() == 3, "disjoint set merges components");

  LruCache<int, std::string> cache(2);
  cache.put(1, "one");
  cache.put(2, "two");
  check(cache.get(1) && *cache.get(1) == "one", "LRU returns stored value");
  cache.put(3, "three");
  check(cache.get(2) == nullptr && cache.get(3), "LRU evicts least-recently-used value");

  const Graph graph{{1, 2}, {3}, {3}, {}};
  check(breadth_first_order(graph, 0) == std::vector<std::size_t>({0, 1, 2, 3}), "BFS order");
  check(depth_first_order(graph, 0) == std::vector<std::size_t>({0, 1, 3, 2}), "DFS order");
  check(topological_sort(graph).has_value() && !has_directed_cycle(graph), "topological sort accepts DAG");
  check(has_directed_cycle({{1}, {0}}), "cycle detection rejects cyclic graph");
  check(connected_components({{1}, {0}, {3}, {2}, {}}) == 3, "connected component count");

  const WeightedGraph weighted{{{1, 4}, {2, 1}}, {{3, 1}}, {{1, 2}, {3, 5}}, {}};
  check(dijkstra(weighted, 0) == std::vector<long long>({0, 3, 1, 4}), "Dijkstra shortest paths");

  check(two_sum({2, 7, 11, 15}, 9) == std::pair<std::size_t, std::size_t>{0, 1}, "two sum indices");
  check(sliding_window_maximum({1, 3, -1, -3, 5, 3, 6, 7}, 3) == std::vector<int>({3, 3, 5, 5, 6, 7}), "sliding window maximum");
  check(longest_unique_substring("abcabcbb") == 3, "longest unique substring");

  check(coin_change_minimum({1, 2, 5}, 11) == 3, "coin change minimum");
  check(longest_increasing_subsequence({10, 9, 2, 5, 3, 7, 101, 18}) == 4, "longest increasing subsequence");
  check(zero_one_knapsack({1, 3, 4}, {15, 20, 30}, 4) == 35, "0/1 knapsack");
  check(edit_distance("kitten", "sitting") == 3, "edit distance");
  check(kmp_search("abxabcabcaby", "abcaby") == 6, "KMP substring search");

  BinaryTreeNode n2{2}, n4{4}, n3{3, &n2, &n4}, n8{8}, n5{5, &n3, &n8};
  check(is_valid_bst(&n5), "BST validation accepts valid tree");
  check(level_order(&n5) == std::vector<std::vector<int>>({{5}, {3, 8}, {2, 4}}), "tree level order");
  check(lowest_common_ancestor_bst(&n5, 2, 4) == &n3, "BST lowest common ancestor");
  n2.value = 9;
  check(!is_valid_bst(&n5), "BST validation catches deep violation");

  if (failures == 0) {
    std::cout << "All algorithm and data-structure tests passed.\n";
    return 0;
  }
  std::cerr << failures << " test(s) failed.\n";
  return 1;
}
