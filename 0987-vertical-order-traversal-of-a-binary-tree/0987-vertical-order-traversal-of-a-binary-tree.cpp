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
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        // col -> row -> multiset of node values (auto-sorted & keeps duplicates)
        map<int, map<int, multiset<int>>> nodes;

        // BFS queue storing {node, {row, col}}
        queue<pair<TreeNode*, pair<int, int>>> q;
        if (root != nullptr) {
            q.push({root, {0, 0}});
        }

        while (!q.empty()) {
            auto curr = q.front();
            q.pop();

            TreeNode* node = curr.first;
            int row = curr.second.first;
            int col = curr.second.second;

            nodes[col][row].insert(node->val);

            if (node->left != nullptr) {
                q.push({node->left, {row + 1, col - 1}});
            }
            if (node->right != nullptr) {
                q.push({node->right, {row + 1, col + 1}});
            }
        }

        vector<vector<int>> ans;
        for (auto& col_pair : nodes) {
            vector<int> column_vals;
            for (auto& row_pair : col_pair.second) {
                for (int val : row_pair.second) {
                    column_vals.push_back(val);
                }
            }
            ans.push_back(column_vals);
        }

        return ans;
    }
};