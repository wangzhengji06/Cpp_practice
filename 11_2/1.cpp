// Problem: This question is about telling whether two trees are exactly the
// same.

// Initial Thought: I can use recursion. left is the same, right is the same,
// then I should return true by checking only my current node. This make it a
// postorder traversal.

struct TreeNode {
  int val;
  TreeNode *left;
  TreeNode *right;
  TreeNode() : val(0), left(nullptr), right(nullptr) {}
  TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
  TreeNode(int x, TreeNode *left, TreeNode *right)
      : val(x), left(left), right(right) {}
};

class Solution {
public:
  bool isSameTree(TreeNode *p, TreeNode *q) {
    if (p != nullptr && q == nullptr) {
      return false;
    } else if (p == nullptr && q != nullptr) {
      return false;
    } else if (p != nullptr && q != nullptr) {
      if (p->val != q->val) {
        return false;
      } else {
        return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
      }
    } else {
      return true;
    }
  }
};
