#include <vector>

using namespace std;

class Solution {
public:
  vector<vector<int>> subsets(vector<int> &nums) {
    vector<vector<int>> results;
    vector<int> result;
    back_track(results, nums, result, 0);
    return results;
  }

  void back_track(vector<vector<int>> &results, const vector<int> &nums,
                  vector<int> &result, int i) {
    if (i == nums.size()) {
      results.push_back(result);
      return;
    }
    result.push_back(nums[i]);
    back_track(results, nums, result, i + 1);
    result.pop_back();
    back_track(results, nums, result, i + 1);
  }
};
