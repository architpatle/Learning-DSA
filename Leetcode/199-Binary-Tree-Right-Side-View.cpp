#include <bits/stdc++.h>
using namespace std;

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
    vector<int> rightSideView(TreeNode *root)
    {
        vector<int> ans;

        if (root == NULL)
            return ans;

        queue<TreeNode *> q;
        q.push(root);
        q.push(NULL);

        TreeNode *prev = root;

        while (q.size() > 0)
        {
            TreeNode *curr = q.front();
            q.pop();

            if (curr == NULL)
            {
                if (q.empty())
                {
                    ans.push_back(prev->val);
                    break;
                }
                ans.push_back(prev->val);
                q.push(NULL);
            }
            else
            {
                if (curr->left)
                    q.push(curr->left);

                if (curr->right)
                    q.push(curr->right);

                prev = curr;
            }
        }
        return ans;
    }
};

// Build a binary tree from level-order input.
// Use INT_MIN to represent NULL.
TreeNode *buildTree(vector<int> values)
{
    if (values.empty() || values[0] == INT_MIN)
        return NULL;

    TreeNode *root = new TreeNode(values[0]);
    queue<TreeNode *> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < values.size())
    {
        TreeNode *current = q.front();
        q.pop();

        if (i < values.size() && values[i] != INT_MIN)
        {
            current->left = new TreeNode(values[i]);
            q.push(current->left);
        }
        i++;

        if (i < values.size() && values[i] != INT_MIN)
        {
            current->right = new TreeNode(values[i]);
            q.push(current->right);
        }
        i++;
    }

    return root;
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

void deleteTree(TreeNode *root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void runTest(vector<int> values, vector<int> expected, int testNo)
{
    TreeNode *root = buildTree(values);

    Solution sol;
    vector<int> result = sol.rightSideView(root);

    bool passed = (result == expected);

    cout << "Test Case " << testNo << ": "
         << (passed ? "PASSED" : "FAILED") << endl;

    cout << "Expected: ";
    printVector(expected);

    cout << "\nGot:      ";
    printVector(result);

    cout << "\n\n";

    deleteTree(root);
}

int main()
{
    // Test Case 1: Example 1.
    runTest(
        {1, 2, 3, INT_MIN, 5, INT_MIN, 4},
        {1, 3, 4},
        1);

    // Test Case 2: Example 2.
    runTest(
        {1, 2, 3, 4, INT_MIN, INT_MIN, INT_MIN, 5},
        {1, 3, 4, 5},
        2);

    // Test Case 3: Empty tree.
    runTest(
        {},
        {},
        3);

    // Test Case 4: Single node.
    runTest(
        {1},
        {1},
        4);

    // Test Case 5: Left-skewed tree.
    runTest(
        {1, 2, INT_MIN, 3, INT_MIN, 4},
        {1, 2, 3, 4},
        5);

    // Test Case 6: Right-skewed tree.
    runTest(
        {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
        {1, 2, 3, 4},
        6);

    // Test Case 7: Complete binary tree.
    runTest(
        {1, 2, 3, 4, 5, 6, 7},
        {1, 3, 7},
        7);

    // Test Case 8: Rightmost node is on the left subtree.
    runTest(
        {1, 2, 3, INT_MIN, 5},
        {1, 3, 5},
        8);

    // Test Case 9: Right child is missing at multiple levels.
    runTest(
        {1, 2, 3, 4, INT_MIN, 5, INT_MIN, 6},
        {1, 3, 5, 6},
        9);

    // Test Case 10: Negative values.
    runTest(
        {-1, -2, -3, -4, INT_MIN, INT_MIN, -5},
        {-1, -3, -5},
        10);

    // Test Case 11: Mixed positive and negative values.
    runTest(
        {10, 5, 15, 2, 7, 12, 20},
        {10, 15, 20},
        11);

    // Test Case 12: Rightmost visible node changes sides.
    runTest(
        {1, 2, 3, INT_MIN, 4, 5, INT_MIN, INT_MIN, 6},
        {1, 3, 5, 6},
        12);

    return 0;
}