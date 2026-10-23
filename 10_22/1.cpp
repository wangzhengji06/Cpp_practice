// Problem: The arrays are split into two parts. Both are incresing
// I need to find the smallest one, which means that I need to find that
// seperate point

// Initial Thought:
// First of all,
// left < right, then it is in the correct order, directly give back 0 position.
// left >= right, then rotation must have happened.
// Can I use binary search?
// After I got the middle, what should I do? I should check its relationship
// with left and right
//
// left < middle -> we got in-order pair, temporarily update
// min = left then go and check right interval
// middle < right -> we got in-order pair, temporarily update min = right then
// go and check left interval.
// What if left == middle and middle >= right? Welp, then min = right What if
// right == middle and middle <= left? Welp, then min =right;
// middle = right and left >= middle, welp, then min = right;
//

// Investigation:
// It seems that when nums[left] == nums[mid] == nums[right], I dont know what
// part to go to.
// Observation:
// Determinication: if all same, then left + 1, right - 1
// if nums[left] <= nums[mid], upodate min = nums[left], search right
// if nums[right] <= nums[mid],up date min= nums[right], search left

// Relection:
// left < right or left == right -> depends on whether you want to alwasy keep
// the correct answer inside interval
// left = mid + 1 right = mid - 1 really depends on what kind of data you want
// to keep inside the interval
//
// Memorizing trick cannot work. If you want to write logical algorithm, you
// really need to write and think. Especially you should try to prove
// mathmatically.

#include <limits>
#include <vector>

using namespace std;

class Solution {
public:
  int findMin(vector<int> &nums) {
    int min = std::numeric_limits<int>::max();

    int left = 0;
    int right = nums.size() - 1;

    while (left <= right) {
      if (nums[left] < nums[right]) {
        return nums[left] < min ? nums[left] : min;
      }
      int mid = (left + right) / 2;
      if (nums[left] == nums[mid] && nums[mid] == nums[right]) {
        min = nums[left] < min ? nums[left] : min;
        ++left;
        --right;
      } else if (nums[left] <= nums[mid]) {
        min = nums[left] < min ? nums[left] : min;
        left = mid + 1;
      } else {
        min = nums[right] < min ? nums[right] : min;
        right = mid;
      }
    }
    return min;
  }
};
