// Initial Thought: The question asks use to find the kth largest element. There
// could be duplicate number.
// Of course this is better than directly asking us to sort the whole array, I
// think we need to use quick sort, and see if we can modify it.
// The problem is it has duplicate elements.

// Here is the pseduo code for quick sort
// take left, right, and array, select a random number x, get [l, a-1] is <
// x,[a, b] = x and [b+1, r] is > x
// keep sorting on [l , a-1], [b+1, r]

// WHat this question asks is only kth largest. So if num.size() - k belongs to
// [a , b], then we get it
// else, if less than a, we go left, else we go right.

// Gap:

// Reflection:

#include <random>
#include <vector>

using namespace std;

class Solution {
public:
  int findKthLargest(vector<int> &nums, int k) {
    return quickSelect(0, static_cast<int>(nums.size()) - 1, nums, k);
  }

  // quickselect function that returns the kth number
  int quickSelect(int l, int r, vector<int> &nums, int k) {
    if (l >= r) {
      return nums[l];
    }
    uniform_int_distribution<int> dist(l, r);
    int x = nums[dist(gen)];
    auto [a, b] = partition(l, r, x, nums);
    if (nums.size() - k < a) {
      return quickSelect(l, a - 1, nums, k);
    } else if (nums.size() - k > b) {
      return quickSelect(b + 1, r, nums, k);
    } else {
      return x;
    }
  }

  // partition
  pair<int, int> partition(int l, int r, int target, vector<int> &nums) {
    // here a stands for everything < a would be less than num[target]
    // b stands for the right guard
    // When i > b then nothing to see
    int a = l;
    int b = r;
    int i = a;

    while (i <= b) {
      if (nums[i] == target) {
        ++i;
      } else if (nums[i] < target) {
        swap(i++, a++, nums);
      } else {
        swap(i, b--, nums);
      }
    }
    return {a, b};
  }

  void swap(int i, int j, vector<int> &nums) {
    int temp = nums[i];
    nums[i] = nums[j];
    nums[j] = temp;
  }

private:
  mt19937 gen{random_device{}()};
};
