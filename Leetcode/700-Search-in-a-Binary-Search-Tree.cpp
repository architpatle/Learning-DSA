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

    TreeNode *ans = NULL;

    void search(TreeNode *root, int key){
        if(root ==NULL)
            return;
        
        if(root->val == key){
            ans = root;
            return;
        }

        search(root->left, key);
        search(root->right, key);
    }

    TreeNode *searchBST(TreeNode *root, int key)
    {
        search(root,key);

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

void printTree(TreeNode *root)
{
    if (root == NULL)
    {
        cout << "null\n";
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

        if (curr->left || curr->right)
        {
            q.push(curr->left);
            q.push(curr->right);
        }
    }

    while (!result.empty() && result.back() == INT_MIN)
        result.pop_back();

    cout << "[";
    for (int i = 0; i < result.size(); i++)
    {
        if (result[i] == INT_MIN)
            cout << "null";
        else
            cout << result[i];

        if (i < result.size() - 1)
            cout << ", ";
    }
    cout << "]\n";
}

void runTest(vector<int> arr, int val, vector<int> expected)
{
    TreeNode *root = buildTree(arr);

    Solution sol;
    TreeNode *result = sol.searchBST(root, val);

    cout << "BST: ";
    for (int x : arr)
    {
        if (x == INT_MIN)
            cout << "null ";
        else
            cout << x << " ";
    }

    cout << "\nSearch value: " << val;

    cout << "\nOutput:   ";
    printTree(result);

    cout << "Expected: ";
    if (expected.empty())
    {
        cout << "null\n";
    }
    else
    {
        printTree(buildTree(expected));
    }

    cout << "-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest(
        {4, 2, 7, 1, 3},
        2,
        {2, 1, 3});

    // Test 2: LeetCode Example 2
    runTest(
        {4, 2, 7, 1, 3},
        5,
        {});

    // Test 3: Search root
    runTest(
        {8, 3, 10, 1, 6, INT_MIN, 14},
        8,
        {8, 3, 10, 1, 6, INT_MIN, 14});

    // Test 4: Search leaf
    runTest(
        {8, 3, 10, 1, 6, INT_MIN, 14},
        1,
        {1});

    // Test 5: Search maximum value
    runTest(
        {8, 3, 10, 1, 6, INT_MIN, 14},
        14,
        {14});

    // Test 6: Search minimum value
    runTest(
        {5, 3, 8, 2, 4, 7, 9},
        2,
        {2});

    // Test 7: Single-node BST, found
    runTest(
        {10},
        10,
        {10});

    // Test 8: Single-node BST, not found
    runTest(
        {10},
        20,
        {});

    // Test 9: Left-skewed BST
    runTest(
        {5, 4, INT_MIN, 3, INT_MIN, 2},
        3,
        {3, 2});

    // Test 10: Right-skewed BST
    runTest(
        {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
        2,
        {2, INT_MIN, 3, INT_MIN, 4});

    // Test 11: Negative values
    runTest(
        {-5, -10, 0, -15, -7, INT_MIN, 5},
        -7,
        {-7});

    // Test 12: Empty tree
    runTest(
        {},
        1,
        {});

    return 0;
}