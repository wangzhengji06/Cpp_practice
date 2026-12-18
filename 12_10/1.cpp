#include <vector>

using namespace std;
class Solution {
public:
  vector<int> searchRange(vector<int> &nums, int target) {
    // search the first value
    int n = static_cast<int>(nums.size());
    int left = 0;
    int right = n - 1;
    // left <= right, I am searching the still possible region until I get let
    // left of left is known to fail the condition
    // right of right is known to pass it
    // so here I am searching for region that is know to have nums[i] >= target
    while (left <= right) {
      int mid = left + (right - left) / 2;
      if (nums[mid] < target) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }
    int lower = left;

    if (lower == n || nums[lower] != target) {
      return {-1, -1};
    }

    left = 0;
    right = n - 1;

    // here though, I am trying to find region that is nums[mid] <= target
    // And I am trying to find the first one that satisfies this condition.
    while (left <= right) {
      int mid = left + (right - left) / 2;
      if (nums[mid] <= target) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }
    int upper = right;
    return vector<int>{lower, upper};
  }
};
