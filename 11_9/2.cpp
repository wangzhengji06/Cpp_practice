// Initial Thought: Linked List + unordered_map?
// When I use get, it will move the node to the head and get the result
// When I use put, if it is full, it will insertAtFront and pop the last, else
// it will just insertAtFront

#include <list>
#include <unordered_map>
#include <utility>
using namespace std;

class LRUCache {
private:
  list<pair<int, int>> m_cache_list; // (key, value)
  unordered_map<int, list<pair<int, int>>::iterator> m_pairs;
  int m_capacity;

public:
  LRUCache(int capacity) : m_capacity(capacity) {}

  int get(int key) {
    auto it = m_pairs.find(key);

    if (it == m_pairs.end()) {
      return -1;
    }

    // Move the accessed node to the front.
    m_cache_list.splice(m_cache_list.begin(), m_cache_list, it->second);

    return it->second->second;
  }

  void put(int key, int value) {
    auto it = m_pairs.find(key);

    // Key already exists: update and move to front.
    if (it != m_pairs.end()) {
      it->second->second = value;

      m_cache_list.splice(m_cache_list.begin(), m_cache_list, it->second);
      return;
    }

    // Evict the least recently used entry if full.
    if (m_cache_list.size() == m_capacity) {
      int oldKey = m_cache_list.back().first;
      m_pairs.erase(oldKey);
      m_cache_list.pop_back();
    }

    // Insert the new entry at the front.
    m_cache_list.emplace_front(key, value);
    m_pairs[key] = m_cache_list.begin();
  }
};
