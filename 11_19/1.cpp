// Initial thought: I need to get to the middle of the linkedlist.
// I will use two pointers, one go two steps, one go one step, and when that two
// steps run into nullptr being next or next next, I know I find the middle
// point

//
struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  bool isPalindrome(ListNode *head) {
    ListNode *slow{head};
    ListNode *fast{head};
    while (fast != nullptr && fast->next != nullptr) {
      slow = slow->next;
      fast = fast->next->next;
    }
    ListNode *mid{slow};

    // now reverse the slow till the tail
    ListNode *prev{nullptr};
    while (slow) {
      ListNode *next = slow->next;
      slow->next = prev;
      prev = slow;
      slow = next;
    }

    ListNode *left = head;
    ListNode *right = prev;

    while (right) {
      if (left->val != right->val) {
        return false;
      }
      left = left->next;
      right = right->next;
    }
    return true;
  }
};
