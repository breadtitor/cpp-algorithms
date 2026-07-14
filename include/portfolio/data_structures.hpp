#pragma once

#include <cstddef>
#include <functional>
#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace portfolio {

template <typename T, typename Compare = std::less<T>>
class BinaryMinHeap {
 public:
  [[nodiscard]] bool empty() const noexcept { return values_.empty(); }
  [[nodiscard]] std::size_t size() const noexcept { return values_.size(); }

  const T& top() const {
    if (empty()) throw std::out_of_range("top() on an empty heap");
    return values_.front();
  }

  void push(T value) {
    values_.push_back(std::move(value));
    sift_up(values_.size() - 1);
  }

  T pop() {
    if (empty()) throw std::out_of_range("pop() on an empty heap");
    T result = std::move(values_.front());
    if (values_.size() == 1) {
      values_.pop_back();
      return result;
    }
    values_.front() = std::move(values_.back());
    values_.pop_back();
    sift_down(0);
    return result;
  }

 private:
  bool before(const T& left, const T& right) const { return compare_(left, right); }

  void sift_up(std::size_t index) {
    while (index > 0) {
      const auto parent = (index - 1) / 2;
      if (!before(values_[index], values_[parent])) break;
      std::swap(values_[index], values_[parent]);
      index = parent;
    }
  }

  void sift_down(std::size_t index) {
    while (true) {
      const auto left = index * 2 + 1;
      const auto right = left + 1;
      auto best = index;
      if (left < values_.size() && before(values_[left], values_[best])) best = left;
      if (right < values_.size() && before(values_[right], values_[best])) best = right;
      if (best == index) break;
      std::swap(values_[index], values_[best]);
      index = best;
    }
  }

  std::vector<T> values_;
  Compare compare_;
};

class Trie {
 public:
  void insert(const std::string& word) {
    Node* node = &root_;
    for (char character : word) {
      auto& child = node->children[character];
      if (!child) child = std::make_unique<Node>();
      node = child.get();
    }
    node->terminal = true;
  }

  [[nodiscard]] bool contains(const std::string& word) const {
    const Node* node = find_prefix(word);
    return node != nullptr && node->terminal;
  }

  [[nodiscard]] bool starts_with(const std::string& prefix) const {
    return find_prefix(prefix) != nullptr;
  }

 private:
  struct Node {
    bool terminal = false;
    std::unordered_map<char, std::unique_ptr<Node>> children;
  };

  const Node* find_prefix(const std::string& value) const {
    const Node* node = &root_;
    for (char character : value) {
      const auto found = node->children.find(character);
      if (found == node->children.end()) return nullptr;
      node = found->second.get();
    }
    return node;
  }

  Node root_;
};

class DisjointSet {
 public:
  explicit DisjointSet(std::size_t size) : parent_(size), rank_(size, 0), components_(size) {
    for (std::size_t i = 0; i < size; ++i) parent_[i] = i;
  }

  std::size_t find(std::size_t value) {
    if (parent_.at(value) != value) parent_[value] = find(parent_[value]);
    return parent_[value];
  }

  bool unite(std::size_t left, std::size_t right) {
    left = find(left);
    right = find(right);
    if (left == right) return false;
    if (rank_[left] < rank_[right]) std::swap(left, right);
    parent_[right] = left;
    if (rank_[left] == rank_[right]) ++rank_[left];
    --components_;
    return true;
  }

  [[nodiscard]] std::size_t components() const noexcept { return components_; }

 private:
  std::vector<std::size_t> parent_;
  std::vector<std::size_t> rank_;
  std::size_t components_;
};

template <typename Key, typename Value>
class LruCache {
 public:
  explicit LruCache(std::size_t capacity) : capacity_(capacity) {
    if (capacity == 0) throw std::invalid_argument("LRU capacity must be positive");
  }

  void put(Key key, Value value) {
    const auto found = index_.find(key);
    if (found != index_.end()) {
      found->second->second = std::move(value);
      touch(found->second);
      return;
    }
    entries_.emplace_front(std::move(key), std::move(value));
    index_[entries_.front().first] = entries_.begin();
    if (entries_.size() > capacity_) {
      index_.erase(entries_.back().first);
      entries_.pop_back();
    }
  }

  Value* get(const Key& key) {
    const auto found = index_.find(key);
    if (found == index_.end()) return nullptr;
    touch(found->second);
    return &found->second->second;
  }

 private:
  using Iterator = typename std::list<std::pair<Key, Value>>::iterator;

  void touch(Iterator entry) {
    entries_.splice(entries_.begin(), entries_, entry);
    index_[entry->first] = entries_.begin();
  }

  std::size_t capacity_;
  std::list<std::pair<Key, Value>> entries_;
  std::unordered_map<Key, Iterator> index_;
};

}  // namespace portfolio
