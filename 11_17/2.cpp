// Initial thought: I can use a iterator to move across the empty part, then
// check the next is either - or + or something else, if it is something else I
// will start from it. if + I will skip, if - I will just * -1 afterwards. I
// skip all the 0s afterwards. I think the part about calculate within range is
// kind of, emmmm, the overflow is UB? right?
//

#include <limits>
#include <string>

using namespace std;
class Solution {
public:
  int myAtoi(string s) {
    size_t i = 0;

    while (i < s.size() && s[i] == ' ') {
      ++i;
    }
    int sign = 1;
    if (i < s.size() && s[i] == '+') {
      ++i;
    } else if (i < s.size() && s[i] == '-') {
      sign = -1;
      ++i;
    }
    int limit = sign == 1 ? std::numeric_limits<int>::max()
                          : std::numeric_limits<int>::min();
    int result = 0;
    while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
      int digit = s[i] - '0';
      if (sign == 1) {
        if (result > (limit - digit) / 10) {
          return limit;
        }
      } else {
        if (result < (limit + digit) / 10) {
          return limit;
        }
      }
      result = result * 10 + sign * digit;
      ++i;
    }
    return result;
  }
};
