#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

/**
 * Definition for a binary tree node.
 */
struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right)
        : val(x), left(left), right(right) {}
};

class Solution
{
public:
    bool ans = true;
    void search(TreeNode *root, int key)
    {
        if (root == NULL)
            return;

        if (root->val != key)
        {
            ans = false;
            return;
        }

        search(root->left, key);
        search(root->right, key);
    }

    bool isUnivalTree(TreeNode *root)
    {
        int key = root->val;

        search(root, key);

        return ans;
    }
};

// INT_MIN represents NULL.
TreeNode *buildTree(vector<int> arr)
{
    if (arr.empty() || arr[0] == INT_MIN)
        return NULL;

    TreeNode *root = new TreeNode(arr[0]);
    queue<TreeNode *> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < arr.size())
    {
        TreeNode *curr = q.front();
        q.pop();

        if (i < arr.size() && arr[i] != INT_MIN)
        {
            curr->left = new TreeNode(arr[i]);
            q.push(curr->left);
        }
        i++;

        if (i < arr.size() && arr[i] != INT_MIN)
        {
            curr->right = new TreeNode(arr[i]);
            q.push(curr->right);
        }
        i++;
    }

    return root;
}

void runTest(vector<int> arr, bool expected)
{
    TreeNode *root = buildTree(arr);

    Solution sol;
    bool result = sol.isUnivalTree(root);

    cout << "Input: ";
    for (int val : arr)
    {
        if (val == INT_MIN)
            cout << "null ";
        else
            cout << val << " ";
    }

    cout << "\nOutput:   " << (result ? "true" : "false");
    cout << "\nExpected: " << (expected ? "true" : "false");
    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest({1, 1, 1, 1, 1, INT_MIN, 1}, true);

    // Test 2: LeetCode Example 2
    runTest({2, 2, 2, 5, 2}, false);

    // Test 3: Single-node tree
    runTest({1}, true);

    // Test 4: All nodes have the same value
    runTest({5, 5, 5, 5, 5, 5, 5}, true);

    // Test 5: Root differs from left child
    runTest({1, 2, 1}, false);

    // Test 6: Root differs from right child
    runTest({1, 1, 2}, false);

    // Test 7: Difference at a deeper level
    runTest({7, 7, 7, 7, 7, 7, 8}, false);

    // Test 8: Left-skewed tree with same values
    runTest({3, 3, INT_MIN, 3, INT_MIN, 3}, true);

    // Test 9: Right-skewed tree with different values
    runTest({4, INT_MIN, 4, INT_MIN, 5}, false);

    // Test 10: All zero values
    runTest({0, 0, 0, 0, 0}, true);

    // Test 11: Different values in the same level
    runTest({9, 9, 9, 9, 8}, false);

    // Test 12: Larger tree with all identical values
    runTest({10, 10, 10, 10, 10, 10, 10, 10, 10}, true);

    return 0;
}