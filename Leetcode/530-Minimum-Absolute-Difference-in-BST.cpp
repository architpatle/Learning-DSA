#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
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
    TreeNode *prev = NULL;
    int getMinimumDifference(TreeNode *root)
    {
        if (root == NULL)
            return INT_MAX;

        int ans = INT_MAX;

        if (root->left != NULL)
        {
            int leftDiff = getMinimumDifference(root->left);
            ans = min(ans, leftDiff);
        }

        if (prev != NULL)
            ans = min(ans, root->val - prev->val);

        prev = root;

        if (root->right != NULL)
        {
            int rightDiff = getMinimumDifference(root->right);
            ans = min(ans, rightDiff);
        }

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

void runTest(vector<int> arr, int expected)
{
    TreeNode *root = buildTree(arr);

    Solution sol;
    int result = sol.getMinimumDifference(root);

    cout << "Input: ";
    for (int val : arr)
    {
        if (val == INT_MIN)
            cout << "null ";
        else
            cout << val << " ";
    }

    cout << "\nOutput:   " << result;
    cout << "\nExpected: " << expected;
    cout << "\nResult:   " << (result == expected ? "PASS" : "FAIL");
    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest({4, 2, 6, 1, 3}, 1);

    // Test 2: LeetCode Example 2
    runTest({1, 0, 48, INT_MIN, INT_MIN, 12, 49}, 1);

    // Test 3: Two nodes
    runTest({5, 3}, 2);

    // Test 4: Consecutive values
    runTest({2, 1, 3}, 1);

    // Test 5: Larger gaps
    runTest({10, 5, 20, 2, 7, 15, 25}, 3);

    // Test 6: Minimum difference between deeper nodes
    runTest({10, 5, 15, 2, 8, 12, 20}, 3);

    // Test 7: Left-skewed BST
    runTest({10, 8, INT_MIN, 6, INT_MIN, 4}, 2);

    // Test 8: Right-skewed BST
    runTest({1, INT_MIN, 3, INT_MIN, 5, INT_MIN, 7}, 2);

    // Test 9: Balanced BST
    runTest({50, 30, 70, 20, 40, 60, 80}, 10);

    // Test 10: Larger values
    runTest({100000, 50000, 150000, 25000, 75000, 125000, 175000}, 25000);

    // Test 11: Minimum difference between non-parent nodes
    runTest({20, 10, 30, 5, 15, 25, 35, INT_MIN, INT_MIN, 14, 16}, 1);

    // Test 12: Closely spaced values
    runTest({100, 50, 150, 49, 51, 149, 151}, 1);

    return 0;
}