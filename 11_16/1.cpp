// initial thought: if a subsequnece from i to j has largest length of k, i.e.
// dp[i][j] = k
// Then, dp[i-1][j+1]... not enought information. I need to know what would be
// Gap: Completely forget about what should I do. I was thiking about using dp
// to store the first and last.
// But is it even necessary? I only need to maintain one, which is the length.
// A better algorithm is to use greed + binary search
// We build an array that maintains the tails[k] to be the smallest tail for a
// subsequence with length = k + 1
// The logic is we iterate over nums. When the num is larger than the last
// number in tail, we push back. Otherwise, we find the first location that is
// larger and eqaul, and replace it.
//
// How does human think of such algorithm? We observce that we usually only want
// the smallerst tail because it opens for more opportunity.
// 

#include <vector>

using namespace std;

class Solution {
public:
  int lengthOfLIS(vector<int> &nums) {
    vector<int> tail;
    for (int num : nums) {
      if (tail.empty() || num > tail.back()) {
        tail.push_back(num);
      } else {
        int left = 0;
        int right = tail.size() - 1;
        while (left <= right) {
          int mid = left + (right - left) / 2;
          if (tail[mid] < num) {
            left = mid + 1;
          } else {
            right = mid - 1;
          }
        }
        tail[left] = num;
      }
    }
    return tail.size();
  }
};
