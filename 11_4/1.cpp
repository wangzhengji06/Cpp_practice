// First thought: An important thing here is, there is no such thing as I first
// mutiply, then divide. I always first divide then multiply.
// 7 8 2 -> here I need 7 / 2 + 1, then times 2.
// 7 6 2 -> here I still need 7 / 2. then times 2
// 7 14 2 -> How do I determine this?
//   if B = 7 k == 2 then A can be 7 * 2 = [7 * 2 - 1,  7 * 2, 7 * 2 + 1]
//   if B = 6, k == 2 then A can be 3 or [6 * 2 - 1, 6 * 2 + 1]
//
//  if A is smaller than B // k, we multiply A with this
//  number
//  if A is == B // k, then we got it
//  else, we test whether A belongs to [B * k - (k - 1), b * k + k - 1], if
//  smaller then return -1, if larger then we just divide by k

// Gap: My mental model is not correct, the important thing here is, after
// devide by k multiple times, the real integer it can achieve can only have two
// possible choices. So I just keep

//

#include <algorithm>
#include <climits>
#include <iostream>
using namespace std;

int transformAtoB(int A, int B, int k) {
  int count = 0;
  if (k == 1) {
    return A == B ? 0 : -1;
  }

  int ans = INT_MAX;
  int target = B;

  for (int m = 0;; ++m) {
    int low = A;
    int high = A;
    for (int d = 0; d <= 32; ++d) {
      if (low == target || high == target) {
        ans = min(ans, d + m);
      }

      low = low / k;
      high = (high + k - 1) / k;
    }

    if (target % k != 0) {
      break;
    }
    target = target / k;
  }
  return ans == INT_MAX ? -1 : ans;
}

int main() {
  int count;
  cin >> count;
  int A;
  int B;
  int k;
  for (int i = 0; i < count; ++i) {
    cin >> A >> B >> k;
    cout << transformAtoB(A, B, k) << '\n';
  }
}
