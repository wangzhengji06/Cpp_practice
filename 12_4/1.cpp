/*
I think I should use two pointers.
prev point to the last unduplicated node. curr points to node the
next unduplicated node. I just make prev -> next = curr;

I make a fake node and make both prev and curr points to it.
If curr -> val != prev -> val, && curr -> val != curr -> next -> val then the
location is found else we need to use a while loop to make curr has a different
value that right now.

Reflection:
The algorithmic approach was correct, but I failed to clearly define and
maintain the loop invariants. I did not revalidate the pointer after advancing
it, incorrectly involved the dummy node in value comparisons, and failed to
properly terminate the resulting linked list after traversal.

When implementing linked list algorithms in the future, I should clearly define
the role of each pointer, distinguish between modifying pointer variables and
modifying node connections, and verify the initialization, maintenance, and
termination of loop invariants.

*/
struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  ListNode *deleteDuplicates(ListNode *head) {
    ListNode fake(0, head);
    ListNode *prev = &fake;
    ListNode *curr = head;

    while (curr != nullptr) {
      if (curr->next != nullptr && curr->val == curr->next->val) {
        int val = curr->val;
        while (curr != nullptr && curr->val == val) {
          curr = curr->next;
        }
        continue;
      }
      ListNode *future = curr->next;
      prev->next = curr;
      prev = curr;
      curr = future;
    }
    prev->next = nullptr;
    return fake.next;
  }
};
