#include <vector>

using namespace std;

class Solution {
public:
  int search(vector<int> &nums, int target) {
    // I want to maintain [left, right] as unsearched range
    int left = 0;
    int right = nums.size() - 1;
    // left <= right will force the result to converge to one number only
    while (left <= right) {
      int mid = left + (right - left) / 2;
      if (nums[mid] == target) {
        return mid;
      } else if (nums[mid] < target) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }
    return -1;
  }
};
