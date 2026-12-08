// Initial Thought:
// Divide the linked list into groups of k nodes.
// For each complete group, reverse the nodes and reconnect
// the reversed group to the previous and next groups.
//
// Use [left, right) to represent the current group.
// left points to the first node of the group.
// right points to the first node AFTER the group.
//
// ---------------------------------------------------------
// Hint 1: Reverse the group without losing references
// ---------------------------------------------------------
//
// Problem:
// Modifying a node's next pointer can destroy the only
// reference to the remaining nodes.
//
// Solution:
// Before changing any next pointer, save the original
// next node.
//
// Maintain:
// - origin: the original head, which becomes the new tail.
// - curr: the head of the already reversed portion.
// - next: the next node to reverse.
// - next_next: temporarily saves the following node.
//
// Initialize curr = left and next = left->next.
// Set curr->next = nullptr only ONCE before the loop.
//
// While next != right:
//   1. Save next->next into next_next.
//   2. Point next->next to curr.
//   3. Advance curr to next.
//   4. Advance next to next_next.
//
// After the loop:
// - curr is the new head of the reversed group.
// - origin is the new tail.
// - origin->next = right reconnects the following nodes.
//
// Important:
// Do not set curr->next = nullptr inside every iteration.
// Otherwise, previously reversed connections will be lost.
//
// ---------------------------------------------------------
// Hint 2: Check whether a complete group of k nodes exists
// ---------------------------------------------------------
//
// Problem:
// right == nullptr does NOT necessarily mean the group
// contains fewer than k nodes.
//
// Example:
// A -> B -> C -> nullptr, k = 3
//
// This is a valid group of 3 nodes.
// Its exclusive right boundary is nullptr.
//
// Solution:
// Starting from left, advance right exactly k times.
//
// Before each advancement:
// - If right == nullptr, fewer than k nodes remain.
// - Stop processing and return the current list.
//
// After k successful advancements:
// - [left, right) contains exactly k nodes.
// - The group can be reversed.
// - right == nullptr is perfectly valid.
//
// Mental Model:
// The number of successful advancements determines
// whether the group is complete, not the final value
// of right.
//
// ---------------------------------------------------------
// Hint 3: Connect consecutive reversed groups
// ---------------------------------------------------------
//
// Problem:
// Reversing a group changes its head.
// We must connect the previous group's tail to
// the current group's new head.
//
// Solution:
// Maintain prev_tail, which points to the tail
// of the previously processed group.
//
// After reversing [left, right):
// - curr is the current group's new head.
// - origin is the current group's new tail.
// - right is the beginning of the next group.
//
// Reconnect:
//   prev_tail->next = curr;
//   origin->next = right;
//
// Then update:
//   prev_tail = origin;
//   left = right;
//
// Problem with the first group:
// There is no previous group's tail.
//
// Solution:
// Create a dummy node whose next pointer initially
// points to head.
//
// Initialize:
//   ListNode dummy(0, head);
//   ListNode* prev_tail = &dummy;
//
// This allows all groups, including the first group,
// to use the same reconnection logic.
//
// Finally:
// Return dummy.next instead of head.
//
// Why?
// The original head may become the tail of the first
// reversed group. Therefore, it may no longer be
// the head of the entire linked list.
//
// ---------------------------------------------------------
// Final Mental Model
// ---------------------------------------------------------
//
// For every iteration:
//
// BEFORE REVERSAL:
// prev_tail -> left -> ... -> group_tail -> right
//
// AFTER REVERSAL AND RECONNECTION:
// prev_tail -> new_head -> ... -> origin -> right
//
// Invariants:
// 1. prev_tail is the tail of the already processed portion.
// 2. left is the first node of the next group to process.
// 3. Every processed group is correctly connected.
// 4. Nodes in an incomplete final group remain unchanged.
//
// Edge cases to consider:
// - Empty list
// - k = 1
// - List length smaller than k
// - List length exactly divisible by k
// - List length not divisible by k
// - The last complete group ends at nullptr
//
// Time Complexity: O(n)
// Space Complexity: O(1)
struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
private:
  ListNode *reverse(ListNode *left, ListNode *right, ListNode *prev_tail) {
    ListNode *origin{left};
    ListNode *curr = left;
    ListNode *next = curr->next;
    curr->next = nullptr;
    while (next != right) {
      ListNode *next_next = next->next;
      next->next = curr;
      curr = next;
      next = next_next;
    }
    origin->next = right;
    prev_tail->next = curr;
    return origin;
  }

public:
  ListNode *reverseKGroup(ListNode *head, int k) {
    ListNode dummy(0, head);
    ListNode *left{head};
    ListNode *right = left;
    ListNode *prev_tail{&dummy};
    // [left, right) always reverse from left to right - 1
    while (right != nullptr) {
      for (int i = 0; i < k; ++i) {
        if (right == nullptr) {
          return dummy.next;
        }
        right = right->next;
      }
      prev_tail = reverse(left, right, prev_tail);
      left = right;
    }
    return dummy.next;
  }
};
