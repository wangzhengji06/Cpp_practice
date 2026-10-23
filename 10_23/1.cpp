// Problem: I need to find a key -> this step is very simple. I need to delete
// it and preserve the relationship -> this step requires considertaion.

// Initial Thought: Search Part - First I use binary search to find the tree
// node. If it is small I go right, otherwise go left. If I meet nullptr, then
// just return root

// Delete Part - First, what if it has no child? Then everything is good
// Second - WHat if it has right child? the parent should connect to right
// child, and right child's left become the original left child
// But what about right child's left child? They should append to the oriignal
// left child's right side. all the way down.

// What if it has no right child? then it only has a left child. left child
// switch to root. Nothing else is needed

// Finally, what if the root is being deleted? then we need to return the newly
// found root. So this is an edge case.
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
  TreeNode *deleteNode(TreeNode *root, int key) {
    if (root == nullptr) {
      return nullptr;
    }
    if (root->val < key) {
      root->right = deleteNode(root->right, key);
    } else if (root->val > key) {
      root->left = deleteNode(root->left, key);
    } else {
      // root -> val == key
      TreeNode *saved_pointer{};
      if (root->left == nullptr && root->right == nullptr) {
        delete root;
      } else if (root->right != nullptr && root->left != nullptr) {
        saved_pointer = root->right;
        TreeNode *node = root->left;
        while (node->right != nullptr) {
          node = node->right;
        }
        node->right = root->right->left;
        root->right->left = root->left;
        delete root;
      } else if (root->right == nullptr) {
        saved_pointer = root->left;
        delete root;
      } else {
        saved_pointer = root->right;
        delete root;
      }
      return saved_pointer;
    }
    return root;
  }
};
