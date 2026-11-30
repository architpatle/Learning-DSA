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
    bool evaluateTree(TreeNode *root)
    {
        if (root->left == NULL)
            return root->val;

        bool left = evaluateTree(root->left);
        bool right = evaluateTree(root->right);

        return root->val == 2 ? left || right : left && right;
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
    bool result = sol.evaluateTree(root);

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
    runTest({2, 1, 3, INT_MIN, INT_MIN, 0, 1}, true);

    // Test 2: LeetCode Example 2
    runTest({0}, false);

    // Test 3: Single true leaf
    runTest({1}, true);

    // Test 4: OR - true || false
    runTest({2, 1, 0}, true);

    // Test 5: OR - false || false
    runTest({2, 0, 0}, false);

    // Test 6: AND - true && true
    runTest({3, 1, 1}, true);

    // Test 7: AND - true && false
    runTest({3, 1, 0}, false);

    // Test 8: AND - false && false
    runTest({3, 0, 0}, false);

    // Test 9: Nested OR
    runTest({2, 2, 3, 0, 0, 1, 1}, true);

    // Test 10: Nested AND
    runTest({3, 2, 3, 0, 1, 1, 1}, false);

    // Test 11: Nested mixed operations
    runTest({2, 3, 2, 1, 0, 0, 1}, true);

    // Test 12: Root AND with nested OR
    runTest({3, 2, 2, 0, 1, 0, 1}, true);

    return 0;
}