// initial thought: I construct a map, a -> b means that if a knows a message it
// will tell b This will finally become a graph like stuff. The problem is how
// do I count how many people are heard? If i am doing a bfs
// 2 -> 1 this situation is okay, because 1 will not be in map. Only one is
// counted
// 2 -> 2 this situation is not okay, they will talk to each other.
// I need to have a list called visited.

// Gap: Time complexity likely is going to be too large. After obversation, it
// seems that if anyone from 1 is the beginner, then it is the same result as
// anyone which is 1 in his friend zone being the beginner instead. The strategy
// should be. for anyone in type 1

#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, q;
  cin >> n >> m >> q;

  // 1. 构建无向图
  vector<vector<int>> friends(n + 1);

  for (int i = 0; i < m; ++i) {
    int u, v;
    cin >> u >> v;
    friends[u].push_back(v);
    friends[v].push_back(u);
  }

  // 2. 保存每个人的类型
  vector<int> type(n + 1);

  for (int i = 1; i <= n; ++i) {
    cin >> type[i];
  }

  // 3. 预处理
  vector<bool> visited(n + 1, false);
  vector<int> answer(n + 1, 1);
  vector<int> seenType2(n + 1, 0);

  int component_id = 0;

  for (int i = 1; i <= n; ++i) {
    if (type[i] == 2 || visited[i]) {
      continue;
    }

    ++component_id;

    queue<int> bfs;
    vector<int> members;

    bfs.push(i);
    visited[i] = true;

    int count = 0;

    while (!bfs.empty()) {
      int curr = bfs.front();
      bfs.pop();

      members.push_back(curr);
      ++count;

      for (int neighbor : friends[curr]) {
        if (type[neighbor] == 1) {
          if (!visited[neighbor]) {
            visited[neighbor] = true;
            bfs.push(neighbor);
          }
        } else {
          // Type 2 只统计，不继续传播
          // 在当前连通分量内去重
          if (seenType2[neighbor] != component_id) {
            seenType2[neighbor] = component_id;
            ++count;
          }
        }
      }
    }

    // 同一个连通分量中的 Type 1 答案相同
    for (int person : members) {
      answer[person] = count;
    }
  }

  // 4. O(1) 回答每次查询
  for (int i = 0; i < q; ++i) {
    int first;
    cin >> first;
    cout << answer[first] << '\n';
  }
}
