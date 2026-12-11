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
    void recoverTree(TreeNode* root) {

        TreeNode* first = nullptr;
        TreeNode* second = nullptr;
        TreeNode* prev = nullptr;

        TreeNode* curr = root;

        while (curr != nullptr) {

            if (curr->left == nullptr) {

                // Check inorder violation
                if (prev != nullptr && prev->val > curr->val) {

                    if (first == nullptr)
                        first = prev;

                    second = curr;
                }

                prev = curr;
                curr = curr->right;
            }

            else {

                TreeNode* predecessor = curr->left;

                while (predecessor->right != nullptr &&
                       predecessor->right != curr) {

                    predecessor = predecessor->right;
                }

                if (predecessor->right == nullptr) {

                    predecessor->right = curr;
                    curr = curr->left;
                }

                else {

                    predecessor->right = nullptr;

                    // Visit current node
                    if (prev != nullptr && prev->val > curr->val) {

                        if (first == nullptr)
                            first = prev;

                        second = curr;
                    }

                    prev = curr;
                    curr = curr->right;
                }
            }
        }

        // Restore BST
        if (first != nullptr && second != nullptr) {
            swap(first->val, second->val);
        }
    }
};
