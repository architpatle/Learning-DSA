#include <iostream>
#include <vector>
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
    bool checkTree(TreeNode *root)
    {
        return root->left->val + root->right->val == root->val ? true : false;
    }
};

void runTest(int rootVal, int leftVal, int rightVal, bool expected)
{
    TreeNode *root = new TreeNode(
        rootVal,
        new TreeNode(leftVal),
        new TreeNode(rightVal));

    Solution sol;
    bool result = sol.checkTree(root);

    cout << "Input: root = " << rootVal
         << ", left = " << leftVal
         << ", right = " << rightVal;

    cout << "\nOutput:   " << (result ? "true" : "false");
    cout << "\nExpected: " << (expected ? "true" : "false");
    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest(10, 4, 6, true);

    // Test 2: LeetCode Example 2
    runTest(5, 3, 1, false);

    // Test 3: Zero values
    runTest(0, 0, 0, true);

    // Test 4: Negative children
    runTest(-10, -4, -6, true);

    // Test 5: Positive and negative children
    runTest(5, 10, -5, true);

    // Test 6: Negative root
    runTest(-5, -2, -3, true);

    // Test 7: Incorrect sum
    runTest(10, 3, 6, false);

    // Test 8: Both children equal zero
    runTest(1, 0, 0, false);

    // Test 9: Mixed values
    runTest(-1, 2, -3, true);

    // Test 10: Boundary values
    runTest(100, 100, 0, true);

    // Test 11: Boundary negative values
    runTest(-100, -50, -50, true);

    // Test 12: One child is zero
    runTest(25, 25, 0, true);

    return 0;
}