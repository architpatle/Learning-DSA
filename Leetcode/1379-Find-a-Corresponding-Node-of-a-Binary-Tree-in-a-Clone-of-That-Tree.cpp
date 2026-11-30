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

    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class Solution
{
public:
    TreeNode *getTargetCopy(TreeNode *original, TreeNode *cloned,
                            TreeNode *target)
    {
        if(cloned == NULL)
            return cloned;

        if(cloned->val == target->val)
            return cloned;
        
        TreeNode *left = getTargetCopy(original->left, cloned->left, target);
        TreeNode *right = getTargetCopy(original->right, cloned->right, target);

        return left == NULL ? right : left;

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

// Find a node by value in the original tree.
TreeNode *findNode(TreeNode *root, int val)
{
    if (root == NULL)
        return NULL;

    if (root->val == val)
        return root;

    TreeNode *left = findNode(root->left, val);

    if (left != NULL)
        return left;

    return findNode(root->right, val);
}

// Print a subtree in level-order format.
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

void runTest(vector<int> arr, int targetVal, vector<int> expected)
{
    TreeNode *original = buildTree(arr);
    TreeNode *cloned = buildTree(arr);

    TreeNode *target = findNode(original, targetVal);

    Solution sol;
    TreeNode *result = sol.getTargetCopy(original, cloned, target);

    cout << "Original tree: ";
    printTree(original);

    cout << "Target value: " << targetVal;

    cout << "\nOutput subtree:   ";
    printTree(result);

    cout << "Expected subtree: ";
    if (expected.empty())
        cout << "null\n";
    else
        printTree(buildTree(expected));

    // Verify that the returned pointer belongs to the cloned tree.
    TreeNode *expectedNode = findNode(cloned, targetVal);
    cout << "Returned cloned node: "
         << (result == expectedNode ? "Correct pointer" : "Incorrect pointer");

    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1
    runTest(
        {7, 4, 3, INT_MIN, INT_MIN, 6, 19},
        3,
        {3, 6, 19});

    // Test 2: Target is the root
    runTest(
        {1, 2, 3},
        1,
        {1, 2, 3});

    // Test 3: Target is a leaf
    runTest(
        {1, 2, 3, 4, 5},
        5,
        {5});

    // Test 4: Target is in the left subtree
    runTest(
        {8, 4, 12, 2, 6, 10, 14},
        4,
        {4, 2, 6});

    // Test 5: Target is in the right subtree
    runTest(
        {8, 4, 12, 2, 6, 10, 14},
        12,
        {12, 10, 14});

    // Test 6: Single-node tree
    runTest(
        {10},
        10,
        {10});

    // Test 7: Left-skewed tree
    runTest(
        {1, 2, INT_MIN, 3, INT_MIN, 4},
        3,
        {3, 4});

    // Test 8: Right-skewed tree
    runTest(
        {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
        2,
        {2, INT_MIN, 3, INT_MIN, 4});

    // Test 9: Negative values
    runTest(
        {-10, -20, -5, -30, INT_MIN, INT_MIN, 0},
        -20,
        {-20, -30});

    // Test 10: Target is a leaf in the right subtree
    runTest(
        {5, 3, 8, 2, 4, 7, 9},
        9,
        {9});

    return 0;
}