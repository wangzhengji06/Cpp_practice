#include <climits>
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
  bool isValidBST(TreeNode *root) { return dfs(root, LLONG_MIN, LLONG_MAX); }

  bool dfs(TreeNode *node, long long lower, long long upper) {
    if (!node) {
      return true;
    }

    if (node->val <= lower || node->val >= upper) {
      return false;
    }

    return dfs(node->left, lower, node->val) &&
           dfs(node->right, node->val, upper);
  }
};
