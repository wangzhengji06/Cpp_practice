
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
  bool isSymmetric(TreeNode *root) {
    if (!root) {
      return true;
    }
    return hasSymChild(root->left, root->right);
  }

  bool hasSymChild(TreeNode *left, TreeNode *right) {
    // should I handle none here? yes I should.
    if (left == nullptr && right == nullptr) {
      return true;
    }
    if ((left != nullptr && right == nullptr) ||
        (left == nullptr && right != nullptr)) {
      return false;
    }
    if (left->val == right->val) {
      return hasSymChild(left->right, right->left) &&
             hasSymChild(left->left, right->right);
    }
    return false;
  }
};
