/*
 * LC 153: Find Minimum in Rotated Sorted Array — Reflection
 *
 * Original attempt: compared nums[mid] with nums[left],
 * looped with `left <= right`, and set `right = mid - 1`.
 *
 * Bugs:
 *   1. `right = mid - 1` can drop the answer. When nums[mid] < nums[left],
 *      mid itself may be the min.            e.g. [2,0,1] -> 2
 *   2. When 2 elements remain, mid == left, so `nums[mid] > nums[left]`
 *      is always false and the search wrongly goes left.
 *                                            e.g. [1,2,3,0] -> 3
 *
 * Root cause: picked the loop condition and update rule from habit
 * instead of deriving them from the invariant.
 *
 * Fix: compare with nums[right], keep mid, loop while left < right.
 *   Invariant: the min is always in [left, right].
 *   - nums[mid] > nums[right] -> min is strictly right of mid
 *   - otherwise               -> min is at mid or to its left
 *   mid < right always holds, so the comparison never degenerates.
 *
 * Takeaways:
 *   - Ask "can mid be the answer?" first.
 *       yes -> right = mid,     while (left < right)
 *       no  -> right = mid - 1, while (left <= right)
 *   - Compare against an anchor mid can never equal (right).
 *   - Trace the 2-element case by hand.
 *   - Test all rotations of small arrays, not just the example.
 */
#include <vector>

using namespace std;

class Solution {
public:
  int findMin(vector<int> &nums) {
    int n = nums.size();
    int left = 0, right = n - 1;
    int ans = 0; // 全是 T 时，最终会被赋成 0；本题答案一定存在

    // check(i) = nums[i] <= nums[n-1]
    // 整个数组上的形状：F F F T T T（上半段为 F，下半段为 T）
    // 目标：找第一个 T，也就是下半段的起点，即最小值
    while (left <= right) {
      int mid = left + (right - left) / 2;
      if (nums[mid] <= nums[n - 1]) {
        ans = mid;       // mid 在下半段，是候选
        right = mid - 1; // 继续去左边找更靠前的 T
      } else {
        left = mid + 1; // mid 在上半段，不可能是答案
      }
    }
    return nums[ans];
  }
};
