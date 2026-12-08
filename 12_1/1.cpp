/*
Initial Thought:
The question asks us to find the largest square matrix that contain only 1.
My intuition is to use dynamic programming.

THe property of Square is that, x = y, and all = 1.
Let dp[i][j] = the largest square length with right bottom at i, j. Some how
this still feels O(n^2) If I iterate from top to bottom, from left to right, I
always reach right bottom the last. For the last bottom, if I know that the one
left up to it has largest

*/
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
  int maximalSquare(vector<vector<char>> &matrix) {
    int result = 0;
    vector<vector<int>> dp{matrix.size(), vector<int>(matrix[0].size(), 0)};
    for (int i = 0; i < dp.size(); ++i) {
      if (matrix[i][0] == '1') {
        dp[i][0] = 1;
        result = 1;
      }
    }
    for (int j = 0; j < dp[0].size(); ++j) {
      if (matrix[0][j] == '1') {
        dp[0][j] = 1;
        result = 1;
      }
    }

    for (int i = 1; i < dp.size(); ++i) {
      for (int j = 1; j < dp[0].size(); ++j) {
        if (matrix[i][j] == '0') {
          dp[i][j] = 0;
        } else {
          dp[i][j] = 1 + min({dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1]});
          result = max(result, dp[i][j]);
        }
      }
    }
    return result * result;
  }
};
