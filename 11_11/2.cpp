struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  ListNode *reverseList(ListNode *head) {
    if (head == nullptr) {
      return nullptr;
    }
    ListNode *curr = head;
    ListNode *next = head->next;
    head->next = nullptr;
    while (next != nullptr) {
      ListNode *next_next = next->next;
      next->next = curr;
      curr = next;
      next = next_next;
    }
    return curr;
  }
};
