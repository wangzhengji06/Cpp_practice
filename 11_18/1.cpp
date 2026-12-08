/*
Initial Thought: I can sort them, then use backtrack. Sort will be O(nlogn).
Backtrack would be, emmm, O(n^3)?
So My time complexity could be O(n^3)?


Gap: This thought is exactly the wrost. Because I am trying to find x, y, z,
such that
nums[x] + nums[y] = nums[z], I can just use two pointers for this question
 */

#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
  vector<vector<int>> threeSum(vector<int> &nums) {
    vector<vector<int>> result;
    sort(nums.begin(), nums.end());
    for (int i{0}; i < nums.size(); ++i) {
      // if previously same element, skip
      if (i != 0 && nums[i] == nums[i - 1]) {
        continue;
      }
      int left{i + 1};
      int right{static_cast<int>(nums.size()) - 1};
      while (left < right) {
        if (nums[left] + nums[right] == -nums[i]) {
          result.push_back({nums[i], nums[left], nums[right]});
          ++left;
          --right;
          while (left < right && nums[left] == nums[left - 1]) {
            ++left;
          }
          while (left < right && nums[right] == nums[right + 1]) {
            --right;
          }
        } else if (nums[left] + nums[right] < -nums[i]) {
          ++left;
        } else {
          --right;
        }
      }
    }
    return result;
  }
};
