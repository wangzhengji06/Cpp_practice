/* Initial Thought:
I need a linked list and a hash map.
Hashmap saves the (key, location of key in the linkedlist)
Linked List has element(key, value).

When a get is called, hashmap is checked, the
value should points to a iterator for the linked list. That one should move to
the front.

When a put is called, if it is found in hash map, it should be moved to the
front, and the value should be changed too.

Else, it is not inserted, we should add new Node to the head, and add a pair to
hashmap.

And if overpass capacity, we should remove the tail, and remove the hashmap pair
also.

Notice here that this has a lot of operation for moving forward. This basically
already showsn that it must be doubly linked list.
*/

#include <iterator>
#include <list>
#include <unordered_map>

using namespace std;

class LRUCache {
private:
  list<std::pair<int, int>> lst;
  unordered_map<int, std::list<pair<int, int>>::iterator> mp;
  int m_capacity;

public:
  LRUCache(int capacity) : m_capacity(capacity) {}

  int get(int key) {
    // if exists in hashmap, return, move to front
    if (!mp.contains(key)) {
      return -1;
    }
    // else, return -1
    else {
      auto it = mp[key];
      lst.splice(lst.begin(), lst, it);
      return it->second;
    }
  }

  void put(int key, int value) {
    // When a put is called, if it is found in hash map, it should be moved to
    // the front, and the value should be changed too.
    if (mp.contains(key)) {
      auto it = mp[key];
      it->second = value;
      lst.splice(lst.begin(), lst, it);
    } else {
      auto it = lst.insert(lst.begin(), {key, value});
      mp[key] = it;
    }
    if (lst.size() > m_capacity) {
      mp.erase(lst.back().first);
      lst.pop_back();
    }
    // Else, it is not inserted, we should add new Node to the head, and add a
    // pair to hashmap.

    // And if overpass capacity, we should remove the tail, and remove the
    // hashmap pair also.
  }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
