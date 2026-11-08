// Problem: this question asks for the combincation sum, and the number can be
// duplicated. coins are not duplicated though.

// Initial Thought: This feels like obvious backtrack. backtrack is, for every
// possible choice here, append the selection, the selection here should be int
// i.

// Gap: it reaches the time limit. is there a faster way to handle this?

// Final Determinication: dp[x] = number of combinations that make amount x
// using the coins processed so far. I know dp[0] = 1, then how to calculate
// dp[x] with relationship to dp[x-1], dp[x-2]..... dp[0]?
// dp[x] = sum(dp[i] where i < x and there exists k in amount s.t. k + i = x)

// Reflection: The previous formula turns out to be used to count permutation
// instead of combination.
// Don't ask how to count the solutions. Ask how to construct every valid
// solution exactly once.
// A counting algorithm must satisfy: 1. Completenese, every valid solution is
// counted. 2. Uniqueness: No valid solution is counted more than once.
// The key shift is from calculating an answer to understanding the structure of
// the solution space.

#include <vector>

using namespace std;

class Solution {
public:
  int change(int amount, vector<int> &coins) {
    vector<int> dp(amount + 1, 0);
    dp[0] = 1;
    for (int i : coins) {
      for (int x = i; x < dp.size(); ++x) {
        dp[x] += dp[x - i];
      }
    }
    return dp[static_cast<int>(dp.size()) - 1];
  }
};
