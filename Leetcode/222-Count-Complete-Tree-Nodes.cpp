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
    int countNodes(TreeNode *root)
    {
        if (root == NULL)
            return 0;

        int leftNodes = 0;
        int rightNodes = 0;

        TreeNode *left = root;
        TreeNode *right = root;

        while (left != NULL)
        {
            left = left->left;
            leftNodes++;
        }

        while (right != NULL)
        {
            right = right->right;
            rightNodes++;
        }

        if (leftNodes == rightNodes)
            return pow(2, leftNodes) - 1;

        return 1 + countNodes(root->left) + countNodes(root->right);
    }
};

// Build a complete binary tree from level-order input.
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
    int result = sol.countNodes(root);

    cout << "Test " << testNo << ": "
         << result
         << " | Expected: " << expected
         << (result == expected ? " | PASS" : " | FAIL")
         << endl;

    deleteTree(root);
}

int main()
{
    // Empty tree
    runTest(1, {}, 0);

    // Single node
    runTest(2, {1}, 1);

    // Complete tree with 2 nodes
    runTest(3, {1, 2}, 2);

    // Complete tree with 3 nodes
    runTest(4, {1, 2, 3}, 3);

    // Perfect binary tree with 7 nodes
    runTest(5, {1, 2, 3, 4, 5, 6, 7}, 7);

    // Complete tree with 6 nodes
    runTest(6, {1, 2, 3, 4, 5, 6}, 6);

    // Complete tree with 5 nodes
    runTest(7, {1, 2, 3, 4, 5}, 5);

    // Complete tree with 4 nodes
    runTest(8, {1, 2, 3, 4}, 4);

    // Perfect binary tree with 15 nodes
    runTest(9,
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15},
            15);

    // Complete tree with 10 nodes
    runTest(10,
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
            10);

    // Complete tree with 12 nodes
    runTest(11,
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12},
            12);

    // Complete tree with 20 nodes
    runTest(12,
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
             11, 12, 13, 14, 15, 16, 17, 18, 19, 20},
            20);

    // Complete tree with 31 nodes
    runTest(13,
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
             11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
             21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31},
            31);

    return 0;
}