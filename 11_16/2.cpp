#include <algorithm>
#include <string>
using namespace std;

class Solution {
public:
  string addStrings(string num1, string num2) {
    string result{};
    int i = num1.size() - 1;
    int j = num2.size() - 1;
    int carry = 0;

    while (i >= 0 || j >= 0 || carry) {
      int a = i >= 0 ? num1[i--] - '0' : 0;
      int b = j >= 0 ? num2[j--] - '0' : 0;

      int sum = a + b + carry;
      int digit = sum % 10;
      carry = sum / 10;
      result.push_back(static_cast<char>('0' + digit));
    }
    reverse(result.begin(), result.end());
    return result;
  }
};
