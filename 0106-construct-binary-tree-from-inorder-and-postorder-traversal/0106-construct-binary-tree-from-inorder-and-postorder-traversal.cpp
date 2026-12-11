/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right)
 *         : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    unordered_map<int, int> mp;
    int postIndex;

    TreeNode* solve(vector<int>& inorder,
                    vector<int>& postorder,
                    int start, int end) {

        if (start > end)
            return nullptr;

        // Last element of postorder is root
        int rootVal = postorder[postIndex--];

        TreeNode* root = new TreeNode(rootVal);

        int mid = mp[rootVal];

        // Build right subtree first
        root->right = solve(inorder, postorder,
                            mid + 1, end);

        // Build left subtree
        root->left = solve(inorder, postorder,
                           start, mid - 1);

        return root;
    }

    TreeNode* buildTree(vector<int>& inorder,
                        vector<int>& postorder) {

        int n = inorder.size();

        postIndex = n - 1;

        // Store inorder positions
        for (int i = 0; i < n; i++) {
            mp[inorder[i]] = i;
        }

        return solve(inorder, postorder, 0, n - 1);
    }
};
