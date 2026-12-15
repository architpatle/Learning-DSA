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
    unordered_set<int> s;

    bool findTarget(TreeNode *root, int k)
    {
        if(root == NULL)
            return false;

        if(s.find(k - root->val) != s.end() )
            return true;
        
        s.insert(root->val);

        return findTarget(root->left, k) || findTarget(root->right, k); 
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

void runTest(vector<int> values, int k, bool expected, int testNo)
{
    TreeNode *root = buildTree(values);

    // Fresh Solution object for every test case.
    Solution sol;
    bool result = sol.findTarget(root, k);

    cout << "Test Case " << testNo << ": "
         << (result == expected ? "PASSED" : "FAILED")
         << " | k = " << k
         << " | Expected: " << (expected ? "true" : "false")
         << " | Got: " << (result ? "true" : "false")
         << endl;

    deleteTree(root);
}

int main()
{
    // Test cases use valid BSTs.

    runTest({5, 3, 6, 2, 4, INT_MIN, 7}, 9, true, 1);
    runTest({5, 3, 6, 2, 4, INT_MIN, 7}, 28, false, 2);

    runTest({2, 1, 3}, 4, true, 3);
    runTest({2, 1, 3}, 1, false, 4);

    runTest({1}, 2, false, 5);
    runTest({1, 0}, 1, true, 6);
    runTest({1, 0}, 0, false, 7);

    runTest({10, 5, 15, 3, 7, INT_MIN, 18}, 22, true, 8);
    runTest({10, 5, 15, 3, 7, INT_MIN, 18}, 20, false, 9);

    runTest({8, 4, 12, 2, 6, 10, 14}, 16, true, 10);
    runTest({8, 4, 12, 2, 6, 10, 14}, 30, false, 11);

    runTest({0, -3, 5, -5, -1, 3, 8}, 2, true, 12);
    runTest({0, -3, 5, -5, -1, 3, 8}, -10, false, 13);

    runTest({20, 10, 30, 5, 15, 25, 35}, 40, true, 14);
    runTest({20, 10, 30, 5, 15, 25, 35}, 100, false, 15);

    return 0;
}