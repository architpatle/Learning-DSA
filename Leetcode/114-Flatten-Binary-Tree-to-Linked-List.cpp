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
    TreeNode *nextRight = NULL;
    void flatten(TreeNode *root)
    {
        if (root == NULL)
            return;

        flatten(root->right);
        flatten(root->left);

        root->left = NULL;
        root->right = nextRight;
        
        nextRight = root;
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

// Collects the flattened right-linked list and checks that all left pointers are NULL.
vector<int> getFlattenedValues(TreeNode *root, bool &valid)
{
    vector<int> result;

    while (root != NULL)
    {
        if (root->left != NULL)
            valid = false;

        result.push_back(root->val);
        root = root->right;
    }

    return result;
}

void printVector(vector<int> arr)
{
    cout << "[";

    for (int i = 0; i < arr.size(); i++)
    {
        if (i > 0)
            cout << ", ";
        cout << arr[i];
    }

    cout << "]";
}

void runTest(vector<int> arr, vector<int> expected)
{
    TreeNode *root = buildTree(arr);

    Solution sol;
    sol.flatten(root);

    bool valid = true;
    vector<int> result = getFlattenedValues(root, valid);

    cout << "Input:    ";
    printVector(arr);

    cout << "\nOutput:   ";
    printVector(result);

    cout << "\nExpected: ";
    printVector(expected);

    cout << "\nLeft pointers NULL: "
         << (valid ? "true" : "false");

    cout << "\nResult: "
         << (result == expected && valid ? "PASS" : "FAIL");

    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest(
        {1, 2, 5, 3, 4, INT_MIN, 6},
        {1, 2, 3, 4, 5, 6});

    // Test 2: LeetCode Example 2
    runTest(
        {},
        {});

    // Test 3: Single-node tree
    runTest(
        {0},
        {0});

    // Test 4: Left-skewed tree
    runTest(
        {1, 2, INT_MIN, 3, INT_MIN, 4},
        {1, 2, 3, 4});

    // Test 5: Right-skewed tree
    runTest(
        {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
        {1, 2, 3, 4});

    // Test 6: Complete binary tree
    runTest(
        {1, 2, 3, 4, 5, 6, 7},
        {1, 2, 4, 5, 3, 6, 7});

    // Test 7: Root with only a right child
    runTest(
        {1, INT_MIN, 2},
        {1, 2});

    // Test 8: Root with only a left child
    runTest(
        {1, 2},
        {1, 2});

    // Test 9: Mixed tree
    runTest(
        {1, 2, 5, 3, INT_MIN, 4, 6},
        {1, 2, 3, 4, 5, 6});

    // Test 10: Negative node values
    runTest(
        {-1, -2, 3, -4, -5, 2, 4},
        {-1, -2, -4, -5, 3, 2, 4});

    // Test 11: Unbalanced tree
    runTest(
        {10, 5, 15, 2, 7, INT_MIN, 20, 1},
        {10, 5, 2, 1, 7, 15, 20});

    // Test 12: Tree with alternating missing children
    runTest(
        {1, 2, 3, INT_MIN, 4, 5, INT_MIN, 6},
        {1, 2, 4, 6, 3, 5});

    return 0;
}