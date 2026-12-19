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
    TreeNode *helper(vector<int> &nums, int st, int end)
    {
        if (st > end)
            return NULL;

        int maxNum = -1;
        int maxIdx = 0;

        for (int i = st; i <= end; i++)
        {
            int currMax = maxNum;
            maxNum = max(maxNum, nums[i]);

            if (currMax != maxNum)
                maxIdx = i;
        }

        TreeNode *root = new TreeNode(nums[maxIdx]);
        root->left = helper(nums, st, maxIdx - 1);
        root->right = helper(nums, maxIdx + 1, end);

        return root;
    }

    TreeNode *constructMaximumBinaryTree(vector<int> &nums)
    {
        return helper(nums, 0, nums.size() - 1);
    }
};

void inorder(TreeNode *root, vector<int> &result)
{
    if (!root)
        return;

    inorder(root->left, result);
    result.push_back(root->val);
    inorder(root->right, result);
}

void preorder(TreeNode *root, vector<int> &result)
{
    if (!root)
        return;

    result.push_back(root->val);
    preorder(root->left, result);
    preorder(root->right, result);
}

void deleteTree(TreeNode *root)
{
    if (!root)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void printVector(vector<int> values)
{
    cout << "[";
    for (int i = 0; i < values.size(); i++)
    {
        cout << values[i];
        if (i + 1 < values.size())
            cout << ", ";
    }
    cout << "]";
}

void runTest(int testNo, vector<int> nums, vector<int> expectedPreorder)
{
    Solution sol;
    TreeNode *root = sol.constructMaximumBinaryTree(nums);

    vector<int> result;
    preorder(root, result);

    cout << "Test " << testNo << ": ";
    printVector(result);
    cout << " | Expected preorder: ";
    printVector(expectedPreorder);
    cout << (result == expectedPreorder ? " | PASS" : " | FAIL") << endl;

    deleteTree(root);
}

int main()
{
    runTest(1,
            {3, 2, 1, 6, 0, 5},
            {6, 3, 2, 1, 5, 0});

    runTest(2,
            {3, 2, 1},
            {3, 2, 1});

    runTest(3,
            {1, 2, 3},
            {3, 2, 1});

    runTest(4,
            {5},
            {5});

    runTest(5,
            {10, 5, 8, 3, 7},
            {10, 8, 7, 5, 3});

    runTest(6,
            {7, 2, 9, 1, 5, 8, 3},
            {9, 7, 2, 8, 5, 3, 1});

    runTest(7,
            {9, 4, 7, 2, 8, 1, 6},
            {9, 8, 7, 4, 2, 1, 6});

    runTest(8,
            {2, 9, 5, 1, 7, 3},
            {9, 7, 5, 2, 1, 3});

    runTest(9,
            {100, 200, 50, 300, 150},
            {300, 200, 100, 50, 150});

    runTest(10,
            {0, 1000, 500, 250, 750},
            {1000, 0, 750, 500, 250});

    runTest(11,
            {8, 3, 6, 1, 9, 4, 7, 2},
            {9, 8, 6, 3, 1, 4, 7, 2});

    runTest(12,
            {4, 1, 6, 0, 3, 5, 2},
            {6, 4, 1, 3, 0, 5, 2});

    return 0;
}