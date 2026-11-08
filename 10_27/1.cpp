// Problem: I need to calculate the product of all the other elemnts for each
// item inside array. We cannot use divide, so we can only use multiply here.

// Initial Reasoning: If we do it in the most straightforward way, it will be
// O(n^2). What kind of calculation can be saved?
// For example, for the first element, 2th -> nth element is mutlitplied. For
// the second elemneet, 1th, 3th -> nth element is multipled.
//

// The gap: I didnt understand what to do, so I asked chatgpt. It turns out
// that, the product is all the products from the left times all the products
// from the right.
// I can indeed reuse previous results pretty easily.

// Final Determination: Iterate twice, first from let to right, then from right
// to left. all it needs to do is to use leftProduct and rightProduct to hold
// the cumulative result.
// Why use this? Because accesing vector is still slower than directly accesing
// a variable stored in the memory.

#include <vector>

using namespace std;

class Solution {
public:
  vector<int> productExceptSelf(vector<int> &nums) {
    vector<int> results(nums.size(), 1);
    int left_product = 1;
    for (int i = 1; i < nums.size(); ++i) {
      results[i] *= nums[i - 1] * left_product;
      left_product *= nums[i - 1];
    }
    int right_product = 1;
    for (int i = nums.size() - 2; i >= 0; --i) {
      results[i] *= nums[i + 1] * right_product;
      right_product *= nums[i + 1];
    }
    return results;
  }
};
