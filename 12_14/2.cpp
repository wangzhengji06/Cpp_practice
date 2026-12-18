// initial thought:
//  Build a map, prerequiste -> after list. BUild another map, key -> degree,
//  means how many courses it relies on Slect the degree = 0, all the after list
//  course degree - 1, select the next 0 visited list if the selected one is
//  also a key, keeps the process, otherwise randomly pick another one from the
//  prerequisites
#include <map>
#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;
class Solution {
public:
  vector<int> findOrder(int numCourses, vector<vector<int>> &prerequisites) {
    unordered_map<int, vector<int>> dependency_map;
    unordered_map<int, int> in_degrees;
    for (vector<int> &maps : prerequisites) {
      dependency_map[maps[1]].push_back(maps[0]);
      ++in_degrees[maps[0]];
    }
    vector<int> result;
    queue<int> q;
    for (int i = 0; i < numCourses; ++i) {
      if (in_degrees[i] == 0) {
        q.push(i);
      }
    }
    while (!q.empty()) {
      int cur = q.front();
      q.pop();
      result.push_back(cur);

      for (int child : dependency_map[cur]) {
        if (--in_degrees[child] == 0) {
          q.push(child);
        }
      }
    }
    if (result.size() != numCourses) {
      return {};
    }

    return result;
  }
};
