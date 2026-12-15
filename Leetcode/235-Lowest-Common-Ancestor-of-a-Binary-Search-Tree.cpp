#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class Solution
{
public:
    TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q)
    {
        if (root == NULL)
            return NULL;

        if (root->val > p->val && root->val > q->val)
        {
            return lowestCommonAncestor(root->left, p, q);
        }
        else if (root->val < p->val && root->val < q->val)
        {
            return lowestCommonAncestor(root->right, p, q);
        }
        else
        {
            return root;
        }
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

TreeNode *findNode(TreeNode *root, int value)
{
    if (root == NULL)
        return NULL;

    if (root->val == value)
        return root;

    if (value < root->val)
        return findNode(root->left, value);

    return findNode(root->right, value);
}

void deleteTree(TreeNode *root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void runTest(vector<int> values, int pVal, int qVal,
             int expected, int testNo)
{
    TreeNode *root = buildTree(values);

    TreeNode *p = findNode(root, pVal);
    TreeNode *q = findNode(root, qVal);

    Solution sol;
    TreeNode *result = sol.lowestCommonAncestor(root, p, q);

    cout << "Test Case " << testNo << ": "
         << ((result != NULL && result->val == expected) ? "PASSED" : "FAILED")
         << " | p = " << pVal
         << " | q = " << qVal
         << " | Expected LCA = " << expected
         << " | Got = ";

    if (result != NULL)
        cout << result->val;
    else
        cout << "NULL";

    cout << endl;

    deleteTree(root);
}

int main()
{
    // Test Case 1: LCA is the root.
    runTest({6, 2, 8, 0, 4, 7, 9, INT_MIN, INT_MIN, 3, 5},
            2, 8, 6, 1);

    // Test Case 2: LCA is one of the given nodes.
    runTest({6, 2, 8, 0, 4, 7, 9, INT_MIN, INT_MIN, 3, 5},
            2, 4, 2, 2);

    // Test Case 3: Both nodes are in the left subtree.
    runTest({6, 2, 8, 0, 4, 7, 9, INT_MIN, INT_MIN, 3, 5},
            0, 5, 2, 3);

    // Test Case 4: Both nodes are in the right subtree.
    runTest({6, 2, 8, 0, 4, 7, 9, INT_MIN, INT_MIN, 3, 5},
            7, 9, 8, 4);

    // Test Case 5: LCA is a deeper ancestor.
    runTest({20, 10, 30, 5, 15, 25, 35, 13, 17},
            13, 17, 15, 5);

    // Test Case 6: Nodes lie on opposite sides of the root.
    runTest({10, 5, 15, 2, 7, 12, 20},
            2, 20, 10, 6);

    // Test Case 7: One node is an ancestor of the other.
    runTest({8, 4, 12, 2, 6, 10, 14},
            4, 6, 4, 7);

    // Test Case 8: LCA is the root of a skewed BST.
    runTest({10, 5, INT_MIN, 2, INT_MIN, 1},
            1, 5, 5, 8);

    // Test Case 9: Both nodes are in a right-skewed BST.
    runTest({1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
            2, 4, 2, 9);

    // Test Case 10: Both nodes are in a left-skewed BST.
    runTest({5, 4, INT_MIN, 3, INT_MIN, 2, INT_MIN, 1},
            1, 3, 3, 10);

    // Test Case 11: Larger BST.
    runTest({50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45},
            10, 45, 30, 11);

    // Test Case 12: LCA is one of the deeper nodes.
    runTest({100, 50, 150, 25, 75, 125, 175, 60, 80},
            60, 80, 75, 12);

    return 0;
}