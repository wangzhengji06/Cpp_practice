#include <algorithm>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
  vector<int> mul(const vector<int> &a, const vector<int> &b) {
    vector<int> result(a.size() + b.size());

    for (int i = 0; i < a.size(); ++i) {
      for (int j = 0; j < b.size(); ++j) {
        result[i + j] += a[i] * b[j];
      }
    }

    for (int i = 0; i < result.size() - 1; ++i) {
      result[i + 1] += result[i] / 10;
      result[i] %= 10;
    }

    while (result.size() > 1 && result.back() == 0) {
      result.pop_back();
    }

    return result;
  }

  string multiply(string num1, string num2) {
    vector<int> a;
    vector<int> b;

    for (char c : num1) {
      a.push_back(c - '0');
    }

    for (char c : num2) {
      b.push_back(c - '0');
    }

    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    vector<int> result{mul(a, b)};

    string res;
    for (int i = result.size() - 1; i >= 0; --i)
      res += '0' + result[i];

    return res;
  }
};
