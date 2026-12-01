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
    vector<int> tree1Leaves;
    vector<int> tree2Leaves;

    void findTree1Leaves(TreeNode *root1)
    {
        if (root1->left == NULL && root1->right == NULL)
        {
            tree1Leaves.push_back(root1->val);
        }

        if (root1->left)
            findTree1Leaves(root1->left);

        if (root1->right)
            findTree1Leaves(root1->right);
    }

    void findTree2Leaves(TreeNode *root2)
    {

        if (root2->left == NULL && root2->right == NULL)
        {
            tree2Leaves.push_back(root2->val);
        }

        if (root2->left)
            findTree2Leaves(root2->left);

        if (root2->right)
            findTree2Leaves(root2->right);
    }

    bool leafSimilar(TreeNode *root1, TreeNode *root2)
    {
        findTree1Leaves(root1);
        findTree2Leaves(root2);

        int size = min(tree1Leaves.size(), tree2Leaves.size());

        for (int i = 0; i < size; i++)
        {
            if (tree1Leaves[i] != tree2Leaves[i])
                return false;
        }

        return tree1Leaves.size() == tree2Leaves.size() ? true : false;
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

void runTest(vector<int> arr1, vector<int> arr2, bool expected)
{
    TreeNode *root1 = buildTree(arr1);
    TreeNode *root2 = buildTree(arr2);

    Solution sol;
    bool result = sol.leafSimilar(root1, root2);

    cout << "Tree 1:    ";
    for (int val : arr1)
    {
        if (val == INT_MIN)
            cout << "null ";
        else
            cout << val << " ";
    }

    cout << "\nTree 2:    ";
    for (int val : arr2)
    {
        if (val == INT_MIN)
            cout << "null ";
        else
            cout << val << " ";
    }

    cout << "\nOutput:    " << (result ? "true" : "false");
    cout << "\nExpected:  " << (expected ? "true" : "false");
    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest(
        {3, 5, 1, 6, 2, 9, 8, INT_MIN, INT_MIN, 7, 4},
        {3, 5, 1, 6, 7, 4, 2, INT_MIN, INT_MIN, INT_MIN, INT_MIN, INT_MIN, INT_MIN, 9, 8},
        true);

    // Test 2: LeetCode Example 2
    runTest(
        {1, 2, 3},
        {1, 3, 2},
        false);

    // Test 3: Single-node trees
    runTest({1}, {1}, true);

    // Test 4: Different single-node values
    runTest({1}, {2}, false);

    // Test 5: Same leaves, different structures
    runTest(
        {1, 2, 3},
        {4, 2, 5},
        false);

    // Test 6: Same leaf sequence, different structures
    runTest(
        {1, 2, 3, 4, 5},
        {9, 4, 8, INT_MIN, INT_MIN, 2, 3},
        true);

    // Test 7: Left-skewed trees
    runTest(
        {1, 2, INT_MIN, 3, INT_MIN, 4},
        {5, 6, INT_MIN, 7, INT_MIN, 4},
        true);

    // Test 8: Right-skewed trees
    runTest(
        {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
        {5, INT_MIN, 6, INT_MIN, 7, INT_MIN, 4},
        true);

    // Test 9: Different number of leaves
    runTest(
        {1, 2, 3},
        {1, 2},
        false);

    // Test 10: Same leaves in different order
    runTest(
        {1, 2, 3, 4, 5},
        {1, 3, 2, INT_MIN, 6, 5, 4},
        false);

    // Test 11: Repeated leaf values
    runTest(
        {1, 2, 2, 3, 3},
        {4, 3, 3, 2, 2},
        true);

    // Test 12: Multiple matching leaves
    runTest(
        {10, 5, 15, 3, 7, 12, 20},
        {1, 3, 2, INT_MIN, INT_MIN, 7, 12},
        true);

    return 0;
}