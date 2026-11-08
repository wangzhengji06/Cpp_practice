// Problem: The question is trying to ask that, (x, y) if there exists a pair
// (a, b) such that a <= x and b >= y, then it is covered.

// Initial Thought: If I do it for every pair, then it would be O(n^2). Can i
// make it O(nlogn)? 1. I sort based on first element. 2. For the second elemnt,
// such as 1, 4, 3, 5, 2, I just get rid of all the elemnts that are not in
// descending mode. This would be O(nlogn + n).

#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
  int removeCoveredIntervals(vector<vector<int>> &intervals) {
    sort(intervals.begin(), intervals.end(),
         [](vector<int> &a, vector<int> &b) {
           if (a[0] != b[0]) {
             return a[0] < b[0];
           }
           return a[1] > b[1];
         });
    int currentMax = -1;
    int result{0};
    for (auto &a : intervals) {
      if (a[1] > currentMax) {
        ++result;
        currentMax = a[1];
      }
    }
    return result;
  }
};
