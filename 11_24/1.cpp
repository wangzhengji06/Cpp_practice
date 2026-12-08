/*
Initial Thought: from i = 0, j = [0, n-1) -> j = n - 1, i = [0, n-1) -> i = n -
1, j = [n - 1, 0) -> j = 0, i = [n - 1, 0)
Then the prefix shuld be 1. i = 1, j  = [0, n -2) -> j = n -1,
So what would be the stopping point?

Prefix should be (n - 1) / 2
*/

#include <vector>
using namespace std;

class Solution {
public:
  vector<vector<int>> generateMatrix(int n) {
    vector<vector<int>> result(n, vector<int>(n, 0));
    int prefix = (n + 1) / 2;
    int curr{1};
    for (int h = 0; h < prefix; ++h) {
      // row 1
      int first = 0 + h;
      int end = n - 1 - h;
      for (int j = first; j < end; ++j) {
        result[first][j] = curr;
        ++curr;
      }
      for (int i = first; i < end; ++i) {
        result[i][end] = curr;
        ++curr;
      }
      for (int j = end; j > first; --j) {
        result[end][j] = curr;
        ++curr;
      }
      for (int i = end; i > first; --i) {
        result[i][first] = curr;
        ++curr;
      }
    }
    if (n % 2 != 0) {
      result[n / 2][n / 2] = curr;
    }
    return result;
  }
};
