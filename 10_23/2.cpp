// Problem: it let me do a bfs on a N-child tree.

// Initial Thought: I keep a queue? yeah first in first out.
// For each layer, I add the node. Then I pop, add that to the result vector,
// and for the popped stuff I start adding every child into queue
// Then I pop agian until there is no element in the queue.

// Now the problem became, how do I keep memorizing like when would a level
// stop?

#include <queue>
#include <vector>
using namespace std;

class Node {
public:
  int val;
  vector<Node *> children;
  Node() {}
  Node(int _val) { val = _val; }
  Node(int _val, vector<Node *> _children) {
    val = _val;
    children = _children;
  }
};

class Solution {
public:
  vector<vector<int>> levelOrder(Node *root) {
    vector<vector<int>> result;
    queue<Node *> level;
    if (root == nullptr) {
      return result;
    }
    level.push(root);
    while (!level.empty()) {
      int size = level.size();
      vector<int> level_value = vector<int>{};
      for (int i = 0; i < size; ++i) {
        // first pop the value
        auto front = level.front();
        level.pop();
        // then add its result to the level_value and append to result
        level_value.push_back(front->val);
        for (Node *child : front->children) {
          level.push(child);
        }
      }
      result.push_back(level_value);
    }
    return result;
  }
};
