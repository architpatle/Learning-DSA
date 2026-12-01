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
    TreeNode *mergeTrees(TreeNode *root1, TreeNode *root2)
    {
        if (root1 == NULL && root2 == NULL)
            return NULL;

        int data;

        if (root1 != NULL && root2 != NULL)
        {
            data = root1->val + root2->val;
        }
        else if (root1 != NULL && root2 == NULL)
        {
            data = root1->val;
        }
        else
        {
            data = root2->val;
        }

        TreeNode *newNode = new TreeNode(data);

        if (root1 != NULL && root2 != NULL)
        {
            newNode->left = mergeTrees(root1->left, root2->left);
            newNode->right = mergeTrees(root1->right, root2->right);
        }
        else if (root1 != NULL && root2 == NULL)
        {
            newNode->left = mergeTrees(root1->left, NULL);
            newNode->right = mergeTrees(root1->right, NULL);
        }
        else
        {
            newNode->left = mergeTrees(NULL, root2->left);
            newNode->right = mergeTrees(NULL, root2->right);
        }

        return newNode;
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

// Prints a tree in level-order format, trimming trailing nulls.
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

void runTest(vector<int> arr1, vector<int> arr2,
             vector<int> expected)
{
    TreeNode *root1 = buildTree(arr1);
    TreeNode *root2 = buildTree(arr2);

    Solution sol;
    TreeNode *result = sol.mergeTrees(root1, root2);

    cout << "Tree 1:    ";
    printTree(root1);

    cout << "\nTree 2:    ";
    printTree(root2);

    cout << "\nOutput:    ";
    printTree(result);

    cout << "\nExpected:  ";
    printTree(buildTree(expected));

    cout << "\n-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest(
        {1, 3, 2, 5},
        {2, 1, 3, INT_MIN, 4, INT_MIN, 7},
        {3, 4, 5, 5, 4, INT_MIN, 7});

    // Test 2: LeetCode Example 2
    runTest(
        {1},
        {1, 2},
        {2, 2});

    // Test 3: Both trees empty
    runTest({}, {}, {});

    // Test 4: First tree empty
    runTest({}, {1, 2, 3}, {1, 2, 3});

    // Test 5: Second tree empty
    runTest({1, 2, 3}, {}, {1, 2, 3});

    // Test 6: Both trees contain only root
    runTest({5}, {10}, {15});

    // Test 7: Overlapping nodes
    runTest(
        {1, 2, 3},
        {4, 5, 6},
        {5, 7, 9});

    // Test 8: Completely separate branches
    runTest(
        {1, 2, INT_MIN},
        {3, INT_MIN, 4},
        {4, 2, 4});

    // Test 9: Negative values
    runTest(
        {-1, -2, 3},
        {1, 2, -3},
        {0, 0, 0});

    // Test 10: Different tree depths
    runTest(
        {1, 2, 3, 4},
        {10, INT_MIN, 20, INT_MIN, INT_MIN, 30},
        {11, 2, 23, 4, INT_MIN, 30});

    // Test 11: One tree is a subtree of the other
    runTest(
        {1, 2, 3, 4, 5},
        {10, 20},
        {11, 22, 3, 4, 5});

    // Test 12: Negative and positive overlapping values
    runTest(
        {-10, -5, 8},
        {5, 10, -3},
        {-5, 5, 5});

    return 0;
}