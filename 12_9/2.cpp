/*
To complete a calculator:
I will use a stack of course.
Pattern1: 1 + 2 - 3 + 4 ....
stack push number, push operator, when it meets another number, it pop the
operator and last number to calculate its value Pattern2: (Pattern1) +
(Pattern1) stack push (, and calculate using pattern 1, until it meets ), then
it pop the stack and store the number back Pattern3: 1 + (Pattern1) emmm I am
really not sure, let me write some code and think about it
*/

#include <cctype>
#include <stack>
#include <string>

using namespace std;

class Solution {
public:
  int calculate(string s) {
    stack<long long> stk;
    long long result = 0;
    long long number = 0;
    int sign = 1;

    for (char c : s) {
      if (isdigit(c)) {
        number = number * 10 + (c - '0');

      } else if (c == '+' || c == '-') {
        result += sign * number;
        number = 0;
        sign = (c == '+') ? 1 : -1;

      } else if (c == '(') {
        // 保存括号外的计算状态
        stk.push(result);
        stk.push(sign);

        // 开始新的计算
        result = 0;
        number = 0;
        sign = 1;

      } else if (c == ')') {
        // 完成括号内的计算
        result += sign * number;
        number = 0;

        // 恢复括号外的计算状态
        result *= stk.top();
        stk.pop();

        result += stk.top();
        stk.pop();
      }
    }

    return result + sign * number;
  }
};
