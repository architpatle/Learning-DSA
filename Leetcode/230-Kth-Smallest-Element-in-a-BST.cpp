#include <bits/stdc++.h>
using namespace std;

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
    int prevOrder = 0;

    int kthSmallest(TreeNode *root, int k)
    {
        if (root == NULL)
            return -1;

        if (root->left != NULL)
        {
            int leftVal = kthSmallest(root->left, k);
            if (leftVal != -1)
                return leftVal;
        }

        if (prevOrder + 1 == k)
            return root->val;

        prevOrder++;

        if (root->right != NULL)
        {
            int rightVal = kthSmallest(root->right, k);
            if (rightVal != -1)
                return rightVal;
        }

        return -1;
    }
};

// Build a binary tree from level-order input.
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
        TreeNode *current = q.front();
        q.pop();

        if (i < values.size() && values[i] != INT_MIN)
        {
            current->left = new TreeNode(values[i]);
            q.push(current->left);
        }
        i++;

        if (i < values.size() && values[i] != INT_MIN)
        {
            current->right = new TreeNode(values[i]);
            q.push(current->right);
        }
        i++;
    }

    return root;
}

void deleteTree(TreeNode *root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void runTest(vector<int> values, int k, int expected, int testNo)
{
    TreeNode *root = buildTree(values);

    // Fresh Solution object for every test case.
    Solution sol;
    int result = sol.kthSmallest(root, k);

    cout << "Test Case " << testNo << ": "
         << (result == expected ? "PASSED" : "FAILED")
         << " | k = " << k
         << " | Expected: " << expected
         << " | Got: " << result << endl;

    deleteTree(root);
}

int main()
{
    // Test cases use valid BSTs.

    runTest({3, 1, 4, INT_MIN, 2}, 1, 1, 1);
    runTest({3, 1, 4, INT_MIN, 2}, 2, 2, 2);
    runTest({3, 1, 4, INT_MIN, 2}, 3, 3, 3);
    runTest({3, 1, 4, INT_MIN, 2}, 4, 4, 4);

    runTest({5, 3, 6, 2, 4, INT_MIN, INT_MIN, 1}, 3, 3, 5);
    runTest({5, 3, 6, 2, 4, INT_MIN, INT_MIN, 1}, 1, 1, 6);
    runTest({5, 3, 6, 2, 4, INT_MIN, INT_MIN, 1}, 6, 6, 7);

    runTest({2, 1, 3}, 1, 1, 8);
    runTest({2, 1, 3}, 2, 2, 9);
    runTest({2, 1, 3}, 3, 3, 10);

    runTest({10, 5, 15, 2, 7, 12, 20}, 4, 10, 11);
    runTest({10, 5, 15, 2, 7, 12, 20}, 5, 12, 12);

    runTest({8, 4, 12, 2, 6, 10, 14}, 7, 14, 13);
    runTest({1}, 1, 1, 14);

    return 0;
}