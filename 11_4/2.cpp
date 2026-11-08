// Initial Thought: These questions use backtrack. But it is much harder in
// terms that you need to plan what kind of combination you can get.
// I was thinking about creating an array to record how many cards left from  1
// to N.
// WHat are the state I need to monitor? Each step it should choose whether it
// is 124 or 111 or 11. so there should be a type info. How to add and select
// though? Like for each i, I can look at the current situation and add either
// of the three types?

#include <iostream>
#include <set>
#include <vector>
using namespace std;

void backtrack(int depth, int start, vector<int> &cnt,
               const vector<vector<int>> &melds, set<vector<int>> &results) {
  if (depth == 4) {
    results.insert(cnt);
    return;
  }

  // iterate against the melds
  for (int i = start; i < (int)melds.size(); ++i) {
    for (int x : melds[i]) {
      ++cnt[x];
    }
    // check if some melds have conflict
    bool valid = true;
    for (int x : cnt) {
      if (x > 4) {
        valid = false;
        break;
      }
    }

    // if no conflict go another level
    if (valid) {
      backtrack(depth + 1, i, cnt, melds, results);
    }

    // remove the card selection
    for (int x : melds[i]) {
      --cnt[x];
    }
  }
}

int main() {
  int n;
  cin >> n;

  vector<int> cnt(n + 1, 0);
  vector<vector<int>> melds;
  set<vector<int>> results;

  for (int i = 1; i <= n; ++i)
    melds.push_back({i, i, i});

  for (int i = 1; i + 2 <= n; ++i)
    melds.push_back({i, i + 1, i + 2});

  // 枚举对子
  for (int i = 1; i <= n; ++i) {
    cnt[i] += 2;
    backtrack(0, 0, cnt, melds, results);
    cnt[i] -= 2;
  }

  cout << results.size() << '\n';
}
