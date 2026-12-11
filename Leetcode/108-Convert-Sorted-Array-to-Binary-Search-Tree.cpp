#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <cmath>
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
    TreeNode *helper(vector<int> &nums, int st, int end)
    {
        if (st > end)
            return NULL;

        int mid = st + (end - st) / 2;

        TreeNode *root = new TreeNode(nums[mid]);

        root->left = helper(nums, st, mid - 1);
        root->right = helper(nums, mid + 1, end);

        return root;
    }

    TreeNode *sortedArrayToBST(vector<int> &nums)
    {
        return helper(nums, 0, nums.size() - 1);
    }
};

// Prints the tree in level-order format, including null markers.
void printTree(TreeNode *root)
{
    if (root == NULL)
    {
        cout << "[]";
        return;
    }

    vector<int> result;
    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {
        TreeNode *curr = q.front();
        q.pop();

        if (curr == NULL)
        {
            result.push_back(INT_MIN);
            continue;
        }

        result.push_back(curr->val);
        q.push(curr->left);
        q.push(curr->right);
    }

    while (!result.empty() && result.back() == INT_MIN)
        result.pop_back();

    cout << "[";

    for (int i = 0; i < result.size(); i++)
    {
        if (i > 0)
            cout << ", ";

        if (result[i] == INT_MIN)
            cout << "null";
        else
            cout << result[i];
    }

    cout << "]";
}

// Checks whether the resulting tree is a valid BST.
bool isValidBST(TreeNode *root, long long low, long long high)
{
    if (root == NULL)
        return true;

    if (root->val <= low || root->val >= high)
        return false;

    return isValidBST(root->left, low, root->val) &&
           isValidBST(root->right, root->val, high);
}

int height(TreeNode *root)
{
    if (root == NULL)
        return 0;

    return 1 + max(height(root->left), height(root->right));
}

bool isHeightBalanced(TreeNode *root)
{
    if (root == NULL)
        return true;

    if (abs(height(root->left) - height(root->right)) > 1)
        return false;

    return isHeightBalanced(root->left) &&
           isHeightBalanced(root->right);
}

void runTest(vector<int> nums)
{
    Solution sol;
    TreeNode *root = sol.sortedArrayToBST(nums);

    cout << "Input: ";
    for (int num : nums)
        cout << num << " ";

    cout << "\nOutput: ";
    printTree(root);

    cout << "\nValid BST: "
         << (isValidBST(root, LLONG_MIN, LLONG_MAX) ? "true" : "false");

    cout << "\nHeight-balanced: "
         << (isHeightBalanced(root) ? "true" : "false");

    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest({-10, -3, 0, 5, 9});

    // Test 2: LeetCode Example 2
    runTest({1, 3});

    // Test 3: Single element
    runTest({5});

    // Test 4: Two elements
    runTest({1, 2});

    // Test 5: Three elements
    runTest({1, 2, 3});

    // Test 6: Four elements
    runTest({1, 2, 3, 4});

    // Test 7: Six elements
    runTest({1, 2, 3, 4, 5, 6});

    // Test 8: Seven elements
    runTest({1, 2, 3, 4, 5, 6, 7});

    // Test 9: Negative values
    runTest({-9, -7, -5, -3, -1});

    // Test 10: Mixed negative and positive values
    runTest({-100, -50, -10, 0, 10, 50, 100});

    // Test 11: Larger even-sized array
    runTest({2, 4, 6, 8, 10, 12, 14, 16});

    // Test 12: Larger odd-sized array
    runTest({-8, -6, -4, -2, 0, 2, 4, 6, 8});

    return 0;
}