/*
Initial Thought:
The key here is, I should remove the number that will cause monotonically
decreasing sequence. Then I remove the last digits if k != 0
Why? Because decreasing means that what is latter
1 4 3 2 6 7 8 -> 4 3 8 -> 1 2 6 7
1 4 3 2 2 1 9 -> 4 3 2 -> 1 2 1 9
The logic here is I want the front number to be the smallest the possible.
Correct? I notice that if I remove 4 then 3 can be the next, and if I remove 3
then 2 can be next.
but I keep remove 2 then 6 will be next,  so I gave up there. 1 2 6 7 8 is
monotonically increasing However, 1 2 2 1 9 still not monotonically increasing,
but why do I remove 2 here? welp I guess it is not monotonically increasing. I
am actually removing the second 2 I think.

SO the logic is really, if there is a decreasing pair, remove the first one.

What about 2 4 3 1 6 7 8 -> remove 3, remove 4, remove 2. So I still have to
look at the first one. Okay I still have to start from i - 1 every time.

What about 1 4 3 0 7 8 9 -> remove 4, remove 3, notice here I cannot remove 1
because it is the first. I need to add logic to protect this.

So, itrerate from 0 to n, if exists i, i + 1 such that num[i]  > num[i + 1],
remove xx.erase(i, 1); then reiterate from i - 1. However, if i == 0, and num[i
+ 1]
== 0, dont do this.

If k != 0, remove from the last.

*/

#include <algorithm>
#include <string>
using namespace std;

class Solution {
public:
  string removeKdigits(string num, int k) {
    int i = 0;

    while (i < static_cast<int>(num.size()) - 1 && k > 0) {
      if (num[i] > num[i + 1]) {
        num.erase(i, 1);
        --k;
        i = max(0, i - 1);
      } else {
        ++i;
      }
    }

    while (k > 0) {
      num.pop_back();
      --k;
    }

    size_t pos = num.find_first_not_of('0');

    if (pos == string::npos)
      return "0";

    return num.substr(pos);
  }
};
