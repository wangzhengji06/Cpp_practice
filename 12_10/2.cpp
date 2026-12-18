// initial thought:
// What? I think I need to arrange the n as some vector, so that I can compare
// each digit. Smallest int that is larger than original. 1206090 The best
// strategy is to select two digits at the back, something like smaller xx
// larger, and swap. 1209709 Starting from the end, check if increasing, and if
// not, swap 987654321
// If no, return -1
// Wait, what about 0?
// 10 The question did not give a clear rule abotu that. I will omit this
// situation and look at it in the future.
//
//
#include <algorithm>
#include <climits>
#include <string>

using namespace std;
class Solution {
public:
  int nextGreaterElement(int n) {
    string s{to_string(n)};
    int len = static_cast<int>(s.size());
    int i = len - 2;
    while (i >= 0) {
      if (s[i] < s[i + 1]) {
        break;
      }
      --i;
    }
    if (i < 0)
      return -1;
    // Now we found the pivot.
    int j = len - 1;
    while (s[j] <= s[i]) {
      --j;
    }
    swap(s[i], s[j]);
    reverse(s.begin() + i + 1, s.end());

    long long r = stoll(s);
    return r > INT_MAX ? -1 : r;
  }
};
