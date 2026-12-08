/*
Initial Thought:
  () must satisfies the stack property, which means that I can push all the (
and when I meet ) I should push (, and finally length needs to be 0. It is more
like select and choice, like backtrack. I can choose to add either ( or ) in
each step. By adding ( I am adding 1, by adding ) I am subtracting 1.


*/
#include <string>
#include <vector>

using namespace std;
class Solution {
public:
  vector<string> generateParenthesis(int n) {
    vector<string> results;
    string s{};
    backtrack(results, s, 0, n);
    return results;
  }

  void backtrack(vector<string> &results, string &s, int quota, int n) {
    if (s.size() == 2 * n) {
      results.push_back(s);
      return;
    }
    int open = (s.size() + quota) / 2;
    if (open < n) {
      s += '(';
      backtrack(results, s, quota + 1, n);
      s.pop_back();
    }
    if (quota > 0) {
      s += ')';
      backtrack(results, s, quota - 1, n);
      s.pop_back();
    }
  }
};
