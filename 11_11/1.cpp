// initial thought: Feels like window because it tasks fro continuous slide.
// I will use two pointers, left, and right to be the interval [left, right)
// right keeps going right and look for new number.
// left is moved when currSum < 0 and right meets a postive number.

// gap:

// final thought:

#include <algorithm>
#include <limits>
#include <vector>
using namespace std;
class Solution {
public:
  int maxSubArray(vector<int> &nums) {
    int left, right = 0;
    int currSum = 0;
    int maxSum = numeric_limits<int>::lowest();
    while (right != nums.size()) {
      if (currSum < 0 && nums[right] > currSum) {
        left = right;
        currSum = nums[left];
      } else {
        currSum += nums[right];
      }
      maxSum = max(currSum, maxSum);
      ++right;
    }
    return maxSum;
  }
};
