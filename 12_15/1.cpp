// Initial Thought: I create a map such as 2 -> a b c
// I do backtrack. I iterate against digits, select one from the key set,
// iterate next, or remove that one
//
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;
class Solution {
public:
  vector<string> letterCombinations(string digits) {
    if (digits.empty())
      return {};
    unordered_map<char, vector<char>> digit_maps = {
        {'2', {'a', 'b', 'c'}}, {'3', {'d', 'e', 'f'}},
        {'4', {'g', 'h', 'i'}}, {'5', {'j', 'k', 'l'}},
        {'6', {'m', 'n', 'o'}}, {'7', {'p', 'q', 'r', 's'}},
        {'8', {'t', 'u', 'v'}}, {'9', {'w', 'x', 'y', 'z'}},
    };
    vector<string> results;
    string result{};
    backtrack(results, digit_maps, digits, 0, result);
    return results;
  }

  void backtrack(vector<string> &results,
                 const unordered_map<char, vector<char>> &digit_maps,
                 const string &digits, int curr, string &result) {
    // When curr == digits.size(), return
    if (curr == digits.size()) {
      results.push_back(result);
      return;
    }
    // IN each digit_maps, select the number, backtrack, pop, backtrak
    char digit{digits[curr]};
    for (const char c : digit_maps.at(digit)) {
      result += c;
      backtrack(results, digit_maps, digits, curr + 1, result);
      result.pop_back();
    }
  }
};
