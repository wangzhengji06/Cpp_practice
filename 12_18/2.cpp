// Initial Thought:
// I use stack, first 0, I push inside
// Next 1, should be safe for me to pop the 0, because 1 > 0
// Next 0, okay push inside because 0 < 1
// Next 2, we need to pop, 0, 1, we calculate min(1, 2), times the number  - 1
// as width, we get 1 Next 1, okay, Next 0, okay, Next 1, not okay, pop 1, 0 get
// 1 [2, 1] meet 3, not okay, pop 2, 1 * 3, get 3
//
// We are maintaing a stack, newly added element must be smaller than the top
// We pushed the index
// We always want to caluclate the min(left, right) * width, and we pop the left
// and middle
#include <algorithm>
#include <stack>
#include <vector>
using namespace std;

class Solution {
public:
  int trap(vector<int> &height) {
    int result = 0;
    stack<int> my_stack;
    for (int i = 0; i < (int)height.size(); ++i) {
      // current bar is taller than the top, keep popping
      while (!my_stack.empty() && height[i] > height[my_stack.top()]) {
        int bottom_index = my_stack.top();
        my_stack.pop();
        // no left wall, cannot hold water
        if (my_stack.empty()) {
          break;
        }
        // only peek the left wall, do not pop it
        int left_index = my_stack.top();
        int water_Height =
            std::min(height[left_index], height[i]) - height[bottom_index];
        result += water_Height * (i - left_index - 1);
      }
      my_stack.push(i);
    }
    return result;
  }
};
