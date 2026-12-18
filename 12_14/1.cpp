// initial thought:
//  i -> n
//  1 - 9 -> 1 - 9;
//  1 -> 1 2 -> 0 3 -> 1 4 -> 1 ... So, if i // 20 == 0 -> 10 -19 group  i
//  1 -> 1 2 -> 0 3 -> 0  4 -> 1 5 -> 0 6 -> 1
#include <string>
class Solution {
public:
  int findNthDigit(int n) {
    long long digits = 1;
    long long count = 9;
    long long start = 1;

    while (n > digits * count) {
      n -= digits * count;
      digits++;
      count *= 10;
      start *= 10;
    }

    long long num = start + (n - 1) / digits;

    std::string s = std::to_string(num);
    return s[(n - 1) % digits] - '0';
  }
};
