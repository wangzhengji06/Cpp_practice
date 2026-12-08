/*
Initial Thought:
I need to calculate the longest subseuqnce of child array.
I let dp[i] to be the longest subsequence length that ends at i.
Then I realzie that I also need to include the tail, so that the number can
directly check which closest index has a tail that is smaller. ANd another more
interesting thing happens. Tail must be monotonically increasing, so I can use
binary search. Then actually I can just use a tail array that only records the
tail.
 */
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
        int right = static_cast<int>(tail.size()) - 1;
        // Remember here that I am searching for the first number that is
        // larger that the target num here.
        while (left <= right) {
          int mid = (left + right) / 2;
          if (tail[mid] >= num) {
            right = mid - 1;
          } else {
            left = mid + 1;
          }
        }
        tail[left] = num;
      }
    }
    return tail.size();
  }
};
