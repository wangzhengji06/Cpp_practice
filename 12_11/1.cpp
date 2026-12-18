// initial thought:
// (0,0)
// (0,1) (1,0)
// (2,0) (1,1) (0,2)
// for k in (0, max(m,n))
// We can get (i, j) where, i in (0, m) && i + j = k
// What is the direction?
// 0 -> i from large to small
// The i from small to large

#include <vector>

using namespace std;
class Solution {
public:
  vector<int> findDiagonalOrder(vector<vector<int>> &mat) {
    vector<int> result;
    int m = mat.size();
    int n = mat[0].size();
    result.reserve(m * n);

    for (int k = 0; k < m + n - 1; ++k) {
      int lo = max(0, k - (n - 1));
      int hi = min(k, m - 1);

      if (k % 2 == 0) {
        for (int i = hi; i >= lo; --i)
          result.push_back(mat[i][k - i]);
      } else {
        for (int i = lo; i <= hi; ++i)
          result.push_back(mat[i][k - i]);
      }
    }

    return result;
  }
};
