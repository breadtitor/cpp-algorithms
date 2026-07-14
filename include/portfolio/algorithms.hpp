#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <deque>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace portfolio {

inline std::optional<std::size_t> binary_search_index(const std::vector<int>& values, int target) {
  std::size_t low = 0;
  std::size_t high = values.size();
  while (low < high) {
    const auto middle = low + (high - low) / 2;
    if (values[middle] < target) low = middle + 1;
    else high = middle;
  }
  if (low < values.size() && values[low] == target) return low;
  return std::nullopt;
}

inline void merge_sort(std::vector<int>& values) {
  std::vector<int> buffer(values.size());
  const auto sort_range = [&](const auto& self, std::size_t begin, std::size_t end) -> void {
    if (end - begin < 2) return;
    const auto middle = begin + (end - begin) / 2;
    self(self, begin, middle);
    self(self, middle, end);
    std::merge(values.begin() + static_cast<std::ptrdiff_t>(begin),
               values.begin() + static_cast<std::ptrdiff_t>(middle),
               values.begin() + static_cast<std::ptrdiff_t>(middle),
               values.begin() + static_cast<std::ptrdiff_t>(end),
               buffer.begin() + static_cast<std::ptrdiff_t>(begin));
    std::copy(buffer.begin() + static_cast<std::ptrdiff_t>(begin),
              buffer.begin() + static_cast<std::ptrdiff_t>(end),
              values.begin() + static_cast<std::ptrdiff_t>(begin));
  };
  sort_range(sort_range, 0, values.size());
}

inline void quick_sort(std::vector<int>& values) {
  const auto sort_range = [&](const auto& self, std::ptrdiff_t low, std::ptrdiff_t high) -> void {
    if (low >= high) return;
    const int pivot = values[static_cast<std::size_t>(low + (high - low) / 2)];
    auto left = low;
    auto right = high;
    while (left <= right) {
      while (values[static_cast<std::size_t>(left)] < pivot) ++left;
      while (values[static_cast<std::size_t>(right)] > pivot) --right;
      if (left <= right) {
        std::swap(values[static_cast<std::size_t>(left)], values[static_cast<std::size_t>(right)]);
        ++left;
        --right;
      }
    }
    if (low < right) self(self, low, right);
    if (left < high) self(self, left, high);
  };
  if (!values.empty()) sort_range(sort_range, 0, static_cast<std::ptrdiff_t>(values.size() - 1));
}

inline void heap_sort(std::vector<int>& values) {
  std::make_heap(values.begin(), values.end());
  std::sort_heap(values.begin(), values.end());
}

using Graph = std::vector<std::vector<std::size_t>>;

inline std::vector<std::size_t> breadth_first_order(const Graph& graph, std::size_t start) {
  if (start >= graph.size()) return {};
  std::vector<std::size_t> order;
  std::vector<bool> visited(graph.size(), false);
  std::queue<std::size_t> frontier;
  visited[start] = true;
  frontier.push(start);
  while (!frontier.empty()) {
    const auto node = frontier.front();
    frontier.pop();
    order.push_back(node);
    for (const auto next : graph[node]) {
      if (next < graph.size() && !visited[next]) {
        visited[next] = true;
        frontier.push(next);
      }
    }
  }
  return order;
}

inline std::vector<std::size_t> depth_first_order(const Graph& graph, std::size_t start) {
  if (start >= graph.size()) return {};
  std::vector<std::size_t> order;
  std::vector<bool> visited(graph.size(), false);
  std::stack<std::size_t> frontier;
  frontier.push(start);
  while (!frontier.empty()) {
    const auto node = frontier.top();
    frontier.pop();
    if (visited[node]) continue;
    visited[node] = true;
    order.push_back(node);
    for (auto it = graph[node].rbegin(); it != graph[node].rend(); ++it) {
      if (*it < graph.size() && !visited[*it]) frontier.push(*it);
    }
  }
  return order;
}

using WeightedGraph = std::vector<std::vector<std::pair<std::size_t, int>>>;

inline std::vector<long long> dijkstra(const WeightedGraph& graph, std::size_t start) {
  const auto infinity = std::numeric_limits<long long>::max();
  std::vector<long long> distance(graph.size(), infinity);
  if (start >= graph.size()) return distance;
  using State = std::pair<long long, std::size_t>;
  std::priority_queue<State, std::vector<State>, std::greater<>> frontier;
  distance[start] = 0;
  frontier.emplace(0, start);
  while (!frontier.empty()) {
    const auto [current_distance, node] = frontier.top();
    frontier.pop();
    if (current_distance != distance[node]) continue;
    for (const auto& [next, weight] : graph[node]) {
      if (next >= graph.size() || weight < 0) continue;
      const auto candidate = current_distance + weight;
      if (candidate < distance[next]) {
        distance[next] = candidate;
        frontier.emplace(candidate, next);
      }
    }
  }
  return distance;
}

inline std::optional<std::vector<std::size_t>> topological_sort(const Graph& graph) {
  std::vector<std::size_t> indegree(graph.size(), 0);
  for (const auto& edges : graph) for (const auto next : edges) if (next < graph.size()) ++indegree[next];
  std::queue<std::size_t> ready;
  for (std::size_t i = 0; i < indegree.size(); ++i) if (indegree[i] == 0) ready.push(i);
  std::vector<std::size_t> order;
  while (!ready.empty()) {
    const auto node = ready.front();
    ready.pop();
    order.push_back(node);
    for (const auto next : graph[node]) if (next < graph.size() && --indegree[next] == 0) ready.push(next);
  }
  if (order.size() != graph.size()) return std::nullopt;
  return order;
}

inline bool has_directed_cycle(const Graph& graph) { return !topological_sort(graph).has_value(); }

inline std::size_t connected_components(const Graph& graph) {
  std::vector<bool> visited(graph.size(), false);
  std::size_t count = 0;
  for (std::size_t start = 0; start < graph.size(); ++start) {
    if (visited[start]) continue;
    ++count;
    std::stack<std::size_t> frontier;
    frontier.push(start);
    while (!frontier.empty()) {
      const auto node = frontier.top();
      frontier.pop();
      if (visited[node]) continue;
      visited[node] = true;
      for (const auto next : graph[node]) if (next < graph.size() && !visited[next]) frontier.push(next);
    }
  }
  return count;
}

inline std::optional<std::pair<std::size_t, std::size_t>> two_sum(const std::vector<int>& values, int target) {
  std::unordered_map<int, std::size_t> seen;
  for (std::size_t i = 0; i < values.size(); ++i) {
    const auto found = seen.find(target - values[i]);
    if (found != seen.end()) return std::pair{found->second, i};
    seen.emplace(values[i], i);
  }
  return std::nullopt;
}

inline std::vector<int> sliding_window_maximum(const std::vector<int>& values, std::size_t window) {
  if (window == 0 || window > values.size()) return {};
  std::deque<std::size_t> candidates;
  std::vector<int> result;
  for (std::size_t i = 0; i < values.size(); ++i) {
    while (!candidates.empty() && candidates.front() + window <= i) candidates.pop_front();
    while (!candidates.empty() && values[candidates.back()] <= values[i]) candidates.pop_back();
    candidates.push_back(i);
    if (i + 1 >= window) result.push_back(values[candidates.front()]);
  }
  return result;
}

inline std::size_t longest_unique_substring(const std::string& value) {
  std::unordered_map<char, std::size_t> last_seen;
  std::size_t left = 0;
  std::size_t best = 0;
  for (std::size_t right = 0; right < value.size(); ++right) {
    const auto found = last_seen.find(value[right]);
    if (found != last_seen.end() && found->second >= left) left = found->second + 1;
    last_seen[value[right]] = right;
    best = std::max(best, right - left + 1);
  }
  return best;
}

inline int coin_change_minimum(const std::vector<int>& coins, int amount) {
  if (amount < 0) return -1;
  std::vector<int> best(static_cast<std::size_t>(amount + 1), amount + 1);
  best[0] = 0;
  for (int current = 1; current <= amount; ++current) {
    for (const int coin : coins) if (coin > 0 && coin <= current) best[current] = std::min(best[current], best[current - coin] + 1);
  }
  return best[amount] > amount ? -1 : best[amount];
}

inline std::size_t longest_increasing_subsequence(const std::vector<int>& values) {
  std::vector<int> tails;
  for (const int value : values) {
    const auto position = std::lower_bound(tails.begin(), tails.end(), value);
    if (position == tails.end()) tails.push_back(value);
    else *position = value;
  }
  return tails.size();
}

inline int zero_one_knapsack(const std::vector<int>& weights, const std::vector<int>& values, int capacity) {
  if (capacity <= 0 || weights.size() != values.size()) return 0;
  std::vector<int> best(static_cast<std::size_t>(capacity + 1), 0);
  for (std::size_t item = 0; item < weights.size(); ++item) {
    if (weights[item] <= 0) continue;
    for (int current = capacity; current >= weights[item]; --current) {
      best[current] = std::max(best[current], best[current - weights[item]] + values[item]);
    }
  }
  return best[capacity];
}

inline std::size_t edit_distance(const std::string& left, const std::string& right) {
  std::vector<std::size_t> previous(right.size() + 1);
  for (std::size_t j = 0; j <= right.size(); ++j) previous[j] = j;
  for (std::size_t i = 1; i <= left.size(); ++i) {
    std::vector<std::size_t> current(right.size() + 1);
    current[0] = i;
    for (std::size_t j = 1; j <= right.size(); ++j) {
      const auto cost = left[i - 1] == right[j - 1] ? 0U : 1U;
      current[j] = std::min({current[j - 1] + 1, previous[j] + 1, previous[j - 1] + cost});
    }
    previous = std::move(current);
  }
  return previous.back();
}

inline std::optional<std::size_t> kmp_search(const std::string& text, const std::string& pattern) {
  if (pattern.empty()) return 0;
  std::vector<std::size_t> prefix(pattern.size(), 0);
  for (std::size_t i = 1, matched = 0; i < pattern.size();) {
    if (pattern[i] == pattern[matched]) prefix[i++] = ++matched;
    else if (matched > 0) matched = prefix[matched - 1];
    else prefix[i++] = 0;
  }
  for (std::size_t i = 0, matched = 0; i < text.size();) {
    if (text[i] == pattern[matched]) {
      ++i;
      if (++matched == pattern.size()) return i - matched;
    } else if (matched > 0) matched = prefix[matched - 1];
    else ++i;
  }
  return std::nullopt;
}

struct BinaryTreeNode {
  int value;
  BinaryTreeNode* left = nullptr;
  BinaryTreeNode* right = nullptr;
};

inline bool is_valid_bst(const BinaryTreeNode* root) {
  const auto validate = [&](const auto& self, const BinaryTreeNode* node, long long low, long long high) -> bool {
    if (!node) return true;
    if (node->value <= low || node->value >= high) return false;
    return self(self, node->left, low, node->value) && self(self, node->right, node->value, high);
  };
  return validate(validate, root, std::numeric_limits<long long>::lowest(), std::numeric_limits<long long>::max());
}

inline std::vector<std::vector<int>> level_order(const BinaryTreeNode* root) {
  if (!root) return {};
  std::queue<const BinaryTreeNode*> frontier;
  frontier.push(root);
  std::vector<std::vector<int>> levels;
  while (!frontier.empty()) {
    const auto level_size = frontier.size();
    auto& level = levels.emplace_back();
    for (std::size_t i = 0; i < level_size; ++i) {
      const auto* node = frontier.front();
      frontier.pop();
      level.push_back(node->value);
      if (node->left) frontier.push(node->left);
      if (node->right) frontier.push(node->right);
    }
  }
  return levels;
}

inline const BinaryTreeNode* lowest_common_ancestor_bst(const BinaryTreeNode* root, int first, int second) {
  if (first > second) std::swap(first, second);
  const auto* node = root;
  while (node) {
    if (second < node->value) node = node->left;
    else if (first > node->value) node = node->right;
    else return node;
  }
  return nullptr;
}

}  // namespace portfolio
