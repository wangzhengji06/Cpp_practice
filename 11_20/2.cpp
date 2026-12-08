/*
Let's think about how to compare the element inside the array.
Larger digit  > Small digit for sure. But if digit is the same, then they
compare the second one. When one has no digit, that last digit should be used to
compare against all other digits. 69  vs 6 -> Wait, here 69 should be put first,
okay. Okay now I know how to compare, but how do I sort? This part is so tricky.
Should I use some existing algorithm that provides a comparator...?


Gap
I tried to compare numbers digit by digit, assuming that the last digit should
be reused when one number runs out. However, this rule does not always produce
the largest concatenated number.

I was overcomplicating the comparison instead of considering the result of
concatenation.

Final Realization The key is to compare a + b with b + a, rather
than comparing individual digits.
- If a + b > b + a, place a before b.
- Use std::sort with a custom comparator.
- Concatenate the sorted strings to get the result.
- Handle the all-zero case separately.
*/

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
  string largestNumber(vector<int> &nums) {
    sort(nums.begin(), nums.end(), [](int a, int b) {
      string s_a = to_string(a);
      string s_b = to_string(b);
      return s_a + s_b > s_b + s_a;
    });
    string result;
    for (auto num : nums) {
      result += to_string(num);
    }
    if (result[0] == '0') {
      result = "0";
    }
    return result;
  }
};
