// initial thought:
// Can I use two stacks? One is normal stack, one maintains the minimum
// if value is smaller than the top of the stakc, push to both stacks
// if value is larger than the top of the stack, it shoud only push to the
// normal stack pop will only pop minimum stack when they have the same front
// getMin() should only retrive the smallest number in stack

#include <stack>
using namespace std;
class MinStack {
public:
  MinStack() {}

  void push(int value) {
    all_stack.push(value);
    if (min_stack.empty() || min_stack.top() >= value) {
      min_stack.push(value);
    }
  }

  void pop() {
    int value = all_stack.top();
    all_stack.pop();
    if (value == min_stack.top()) {
      min_stack.pop();
    }
  }

  int top() { return all_stack.top(); }

  int getMin() { return min_stack.top(); }

private:
  stack<int> all_stack;
  stack<int> min_stack;
};

/**
 * Your MinStack object will be instantiated and called as such:
 * MinStack* obj = new MinStack();
 * obj->push(value);
 * obj->pop();
 * int param_3 = obj->top();
 * int param_4 = obj->getMin();
 */
