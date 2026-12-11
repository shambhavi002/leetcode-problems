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

class Solution {
public:
    int ans = INT_MIN;

    int maxGain(TreeNode* root) {
        if (root == nullptr) {
            return 0;
        }

        // Ignore negative contributions.
        int left = max(0, maxGain(root->left));
        int right = max(0, maxGain(root->right));

        // Maximum path passing through this node.
        int currentSum = root->val + left + right;

        ans = max(ans, currentSum);

        // Return the maximum one-sided path.
        return root->val + max(left, right);
    }

    int maxPathSum(TreeNode* root) {
        ans = INT_MIN;
        maxGain(root);
        return ans;
    }
};
