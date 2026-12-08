[120;5u#include <stack>
#include <string>

using namespace std;

class Solution {
public:
  bool isValid(string s) {
    stack<char> char_stack;
    // if it is ( { [, then push into stack
    // if it is ) } ], then check if stack's front. If empty, then false. if
    // not, pop and see if it matches, if not match return false.
    // After traversal, the stack should be empty
    for (char c : s) {
      if (c == '(' || c == '{' || c == '[') {
        char_stack.push(c);
      } else {
        if (char_stack.empty()) {
          return false;
        } else {
          char top = char_stack.top();
          char_stack.pop();
          if (c == ')' && top != '(') {
            return false;
          } else if (c == ']' && top != '[') {
            return false;
          } else if (c == '}' && top != '{') {
            return false;
          } else {
	    continue;
	  }
        }
      }
    }
    return char_stack.empty();
  }
};
