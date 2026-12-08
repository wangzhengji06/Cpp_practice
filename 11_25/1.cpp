/*
Initial thought: if [0, b] has the longest substring with length k,
THen [0, b + 1] would have what? Nope I actually dont know with this little
information. Maybe using two pointers would be better...?x
I know two pointers point to something like b a b, then adding another b would
not make it correct.... Omg, what should I do here?
Oh yeah we need to define dp[i][j]
if s[i] == s[j] then dp[i][j] = dp[i+1][j-1] + 2
else dp[i][j] = max(dp[i+1][j], dp[i][j-1])

WHat should be the order I used to fill in this 2d array? If I want to know
dp[i][j], then I need i +1, j - 1, so i is decreasing while j is increasing.
I should start from right side for i, and left side for j. But also i must be <=
j.

AFter drawing the graph, I understand that I should fill the case for i == j all
equals to 1 first.
if the first diagnol is j + i = s.size() - 1
Then the second diagnol is i = s.size() - j - 2, is from 0, s.size() - 2
The it keeps going
*/

#include <string>
#include <vector>

using namespace std;
class Solution {
public:
  int longestPalindromeSubseq(string s) {
    int n = s.size();
    if (n == 0)
      return 0;
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
      dp[i][i] = 1;
    }
    for (int k = 1; k < n; ++k) {
      for (int j = k; j < n; ++j) {
        int i = j - k;
        if (s[i] == s[j]) {
          dp[i][j] = dp[i + 1][j - 1] + 2;
        } else {
          dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
        }
      }
    }
    return dp[0][n - 1];
  }
};
