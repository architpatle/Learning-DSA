#include <bits/stdc++.h>
using namespace std;

/**
 * Definition for a binary tree node.
 */
struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode() : val(0), left(NULL), right(NULL) {}
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
    TreeNode(int x, TreeNode *left, TreeNode *right)
        : val(x), left(left), right(right) {}
};

class Solution
{
public:
    int findBottomLeftValue(TreeNode *root)
    {
        queue<TreeNode *> q;
        q.push(root);

        int ans = root->val;

        while (!q.empty())
        {
            int size = q.size();
            ans = q.front()->val;

            for (int i = 0; i < size; i++)
            {
                TreeNode *curr = q.front();
                q.pop();

                if (curr->left)
                    q.push(curr->left);

                if (curr->right)
                    q.push(curr->right);
            }
        }

        return ans;
    }
};

// Build binary tree using compact level-order input.
// Use INT_MIN to represent NULL.
TreeNode *buildTree(vector<int> values)
{
    if (values.empty() || values[0] == INT_MIN)
        return NULL;

    TreeNode *root = new TreeNode(values[0]);
    queue<TreeNode *> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < values.size())
    {
        TreeNode *curr = q.front();
        q.pop();

        if (i < values.size() && values[i] != INT_MIN)
        {
            curr->left = new TreeNode(values[i]);
            q.push(curr->left);
        }
        i++;

        if (i < values.size() && values[i] != INT_MIN)
        {
            curr->right = new TreeNode(values[i]);
            q.push(curr->right);
        }
        i++;
    }

    return root;
}

void deleteTree(TreeNode *root)
{
    if (!root)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void runTest(int testNo, vector<int> values, int expected)
{
    TreeNode *root = buildTree(values);

    Solution sol;
    int result = sol.findBottomLeftValue(root);

    cout << "Test " << testNo << ": "
         << result
         << " | Expected: " << expected
         << (result == expected ? " | PASS" : " | FAIL")
         << endl;

    deleteTree(root);
}

int main()
{
    // Example 1
    runTest(1,
            {2, 1, 3},
            1);

    // Example 2
    runTest(2,
            {1, 2, 3, 4, INT_MIN, 5, 6, INT_MIN, INT_MIN, 7},
            7);

    // Single node
    runTest(3,
            {10},
            10);

    // Left-skewed tree
    runTest(4,
            {1, 2, INT_MIN, 3, INT_MIN, 4},
            4);

    // Right-skewed tree
    runTest(5,
            {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
            4);

    // Complete binary tree
    runTest(6,
            {1, 2, 3, 4, 5, 6, 7},
            4);

    // Last level has only a left child
    runTest(7,
            {1, 2, 3, 4, 5, 6},
            4);

    // Last level has nodes on both sides
    runTest(8,
            {10, 5, 15, 2, 7, 12, 20},
            2);

    // Leftmost node is negative
    runTest(9,
            {-1, -2, -3, -4, INT_MIN, INT_MIN, -5},
            -4);

    // Irregular tree
    runTest(10,
            {1, 2, 3, INT_MIN, 4, 5, INT_MIN, INT_MIN, 6},
            6);

    // Deepest level has a single right-side node
    runTest(11,
            {1, 2, 3, 4, INT_MIN, INT_MIN, 5, 6},
            6);

    // Leftmost node at the deepest level
    runTest(12,
            {8, 4, 12, 2, 6, 10, 14, 1},
            1);

    // Negative and positive values
    runTest(13,
            {0, -10, 10, -20, -5, 5, 20},
            -20);

    return 0;
}