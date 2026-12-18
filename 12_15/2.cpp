// Initial Thought:
// 123 -》 1 * 1 + 2 * 10 + 3 * 100？
// if - then we record that it is minus?
//  I feel like the hard part is cannot exceed intmax.
#include <limits>

class Solution {
public:
  int reverse(int x) {
    int res = 0;
    while (x != 0) {
      int digit = x % 10;
      // We need to prevent res to
      if (res > std::numeric_limits<int>::max() / 10 ||
          res == std::numeric_limits<int>::max() / 10 && digit > 7) {
        return 0;
      }
      if (res < std::numeric_limits<int>::min() / 10 ||
          res == std::numeric_limits<int>::min() / 10 && digit < -8) {
        return 0;
      }

      res = res * 10 + digit;
      x /= 10;
    }
    return res;
  }
};
