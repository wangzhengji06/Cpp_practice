/*
Initial Thought:
I think I will just use dfs. I also need to use visited to avoid double
comupation. The idea is, I iterate the nonvisited grid, if equals to 1, I will
visit all 4 directions if it is unvisited, and keep going. After it is done, I
will plus 1 to the result. Actually even better, marks the visited as -1

 */

#include <vector>

using namespace std;

class Solution {
public:
  int numIslands(vector<vector<char>> &grid) {
    int result{0};
    for (int i = 0; i < grid.size(); ++i) {
      for (int j = 0; j < grid[0].size(); ++j) {
        if (grid[i][j] == '1') {
          dfs(grid, i, j);
          ++result;
        }
      }
    }
    return result;
  }

  void dfs(vector<vector<char>> &grid, int i, int j) {
    grid[i][j] = '0';
    auto j_limit = grid[0].size();
    auto i_limit = grid.size();
    // i -1, j
    if (i - 1 >= 0 && grid[i - 1][j] == '1') {
      dfs(grid, i - 1, j);
    }
    // i + 1, j
    if (i + 1 < i_limit && grid[i + 1][j] == '1') {
      dfs(grid, i + 1, j);
    }
    // i, j -1
    if (j - 1 >= 0 && grid[i][j - 1] == '1') {
      dfs(grid, i, j - 1);
    }
    // i, j +1
    if (j + 1 < j_limit && grid[i][j + 1] == '1') {
      dfs(grid, i, j + 1);
    }
  }
};
