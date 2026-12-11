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
    bool helper(TreeNode *root, TreeNode *min, TreeNode *max)
    {
        if (root == NULL)
            return true;

        if (min != NULL && root->val <= min->val)
            return false;

        if (max != NULL && root->val >= max->val)
            return false;

        return helper(root->left, min, root) && helper(root->right, root, max);
    }

    bool isValidBST(TreeNode *root)
    {
        return helper(root, NULL, NULL);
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
    bool result = sol.isValidBST(root);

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
    cout << "\nResult:   " << (result == expected ? "PASS" : "FAIL");
    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest({2, 1, 3}, true);

    // Test 2: LeetCode Example 2
    runTest({5, 1, 4, INT_MIN, INT_MIN, 3, 6}, false);

    // Test 3: Single-node tree
    runTest({1}, true);

    // Test 4: Valid BST with negative values
    runTest({0, -5, 5}, true);

    // Test 5: Duplicate values are not allowed
    runTest({2, 2, 3}, false);

    // Test 6: Duplicate value in right subtree
    runTest({2, 1, 2}, false);

    // Test 7: Invalid BST - deep left descendant exceeds root
    runTest({10, 5, 15, INT_MIN, INT_MIN, 6, 20}, false);

    // Test 8: Invalid BST - deep right descendant is less than root
    runTest({10, 5, 15, 2, 12}, false);

    // Test 9: Valid left-skewed BST
    runTest({5, 3, INT_MIN, 2, INT_MIN, 1}, true);

    // Test 10: Valid right-skewed BST
    runTest({1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4}, true);

    // Test 11: Valid balanced BST
    runTest({8, 4, 12, 2, 6, 10, 14}, true);

    // Test 12: Invalid - duplicate deep inside subtree
    runTest({10, 5, 15, 2, 10}, false);

    // Test 13: INT_MIN is a valid node value
    runTest({0, INT_MIN + 1, 1}, true);

    // Test 14: INT_MAX is a valid node value
    runTest({0, -1, INT_MAX}, true);

    // Test 15: Valid BST with both integer boundaries
    runTest({0, INT_MIN, INT_MAX}, true);

    return 0;
}