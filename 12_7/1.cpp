/*
Initial thought: super hard question for me.


*/
#include <unordered_map>
#include <vector>
using namespace std;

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
  TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder) {
    unordered_map<int, int> location;
    for (int i = 0; i < preorder.size(); ++i) {
      location.insert({inorder[i], i});
    }
    int pre_idx = 0;
    return dfs(preorder, inorder, pre_idx, location, 0,
               static_cast<int>(preorder.size()) - 1);
  }
  TreeNode *dfs(vector<int> &preorder, vector<int> &inorder, int &pre_idx,
                unordered_map<int, int> &location, int left, int right) {
    if (left > right)
      return nullptr;
    int val = preorder[pre_idx++];
    TreeNode *root = new TreeNode(val);
    int mid = location[val];
    root->left = dfs(preorder, inorder, pre_idx, location, left, mid - 1);
    root->right = dfs(preorder, inorder, pre_idx, location, mid + 1, right);
    return root;
  }
};
