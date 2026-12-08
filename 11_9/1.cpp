// Initial thought: dp[i][j] the maximum length of substring that starts with i.
// dp[i][j] = dp[i+1][j] okay I realize that dp is not good because I do not
// know the information about what kind of letters I have What about moving
// windows? I use visited set to maintain the contained letters. I need two
// tracers. [left, right) would be our window we move right by 1. What shoudl
// happen? if right - 1 not in visited, the only right is moved. Length is
// recorded. Else, if right - 1 is in visited, left = right - 1,

// Gap:

// Final thought:
#include <algorithm>
#include <string>
#include <unordered_set>
using namespace std;

class Solution {
public:
  int lengthOfLongestSubstring(std::string s) {
    int l = 0;
    int r = 0;
    int maxLength = 0;
    unordered_set<int> visited{};
    while (r < s.size()) {
      if (!visited.contains(s[r])) {
        visited.insert(s[r]);
        ++r;
        maxLength = max(maxLength, r - l);
      } else {
        // move left all the way until I get rid of visited.
        // Remember r - 1 is the current right
        while (visited.contains(s[r])) {
          visited.erase(s[l]);
          ++l;
        }
      }
    }
    return maxLength;
  }
};
