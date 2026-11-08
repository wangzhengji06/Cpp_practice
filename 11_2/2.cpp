// problem: it is asking me to find the number of 0 and 1s(cannot be
// consecutive) in an interval. There will be two quests.

// Initial Thought: Getting the number of 0 and 1(not consecutive) can be
// handled with greed algorithm. is there a quicker way? Probably not as it is
// definitely O(n) at best. But the quests need to be raised twice. How can the
// second quest use the first one's result?
// if the first interval has 1 side == 1, then the side attached to 0 can be
// calculated seperately.
// What happens to the side that has 1?
// 0 0 1 | 1 1 1 -> here it is still 2
// 0 0 1 | 1 1 1 1 -> here it changes from 2 to 3.
// The solution seems to be check the numer of consecutive 1s

// Gap: because n and h are bascially large numbers, using greed algorithm is
// not efficient.
// alternative is to use prefix sum. But prefix sum met a problem that when 1 is
// reached, it might not be the real number.
// So we also maintain a vector that tells where is the next 0.

// When quest come, we first calculate the element contributed all the way until
// next 0 if the value is 1
// Then we calculate prefix sum's difference

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
  int n, q;
  cin >> n >> q;
  string s;
  cin >> s;
  vector<int> prefix_sum(s.size(), 0);
  vector<int> next_zero(s.size(), 0);
  {
    // only used to construct the two vectors
    int sum = 0;
    bool next = true;
    for (int i = 0; i < s.size(); ++i) {
      if (s[i] == '0') {
        sum += 1;
        next = true;
      } else {
        if (next == true) {
          sum += 1;
          next = false;
        } else {
          next = true;
        }
      }
      prefix_sum[i] = sum;
    }
    int j = s.size();
    for (int i = s.size() - 1; i >= 0; --i) {
      if (s[i] == '0') {
        j = i;
      }
      next_zero[i] = j;
    }
  }

  // now we can handle the quests
  int l;
  int r;
  while (q--) {
    int l, r;
    cin >> l >> r;
    --l;
    --r;

    int mid = min(next_zero[l], r + 1);
    int length = mid - l;
    int result = (length + 1) / 2;
    if (mid <= r) {
      result += prefix_sum[r] - (mid == 0 ? 0 : prefix_sum[mid - 1]);
    }
    cout << result << '\n';
  }
}
