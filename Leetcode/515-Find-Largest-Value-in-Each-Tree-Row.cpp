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
    vector<int> largestValues(TreeNode *root)
    {
        vector<int> ans;

        if (root == NULL)
            return ans;

        queue<TreeNode *> q;
        q.push(root);
        q.push(NULL);

        int maxNum = INT32_MIN;

        while (!q.empty())
        {
            TreeNode *curr = q.front();
            q.pop();

            if (curr == NULL)
            {
                if (q.empty())
                {
                    ans.push_back(maxNum);
                    break;
                }
                ans.push_back(maxNum);
                maxNum = INT32_MIN;
                q.push(NULL);
            }
            else
            {
                maxNum = max(maxNum, curr->val);

                if (curr->left)
                    q.push(curr->left);

                if (curr->right)
                    q.push(curr->right);
            }
        }
        return ans;
    }
};

// Build binary tree using compact level-order input.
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
        TreeNode *curr = q.front();
        q.pop();

        if (i < values.size() && values[i] != INT_MIN)
        {
            curr->left = new TreeNode(values[i]);
            q.push(curr->left);
        }
        i++;

        if (i < values.size() && values[i] != INT_MIN)
        {
            curr->right = new TreeNode(values[i]);
            q.push(curr->right);
        }
        i++;
    }

    return root;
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

void runTest(int testNo, vector<int> values, vector<int> expected)
{
    TreeNode *root = buildTree(values);

    Solution sol;
    vector<int> result = sol.largestValues(root);

    cout << "Test " << testNo << ": ";
    printVector(result);
    cout << " | Expected: ";
    printVector(expected);
    cout << (result == expected ? " | PASS" : " | FAIL") << endl;

    deleteTree(root);
}

int main()
{
    runTest(1,
            {1, 3, 2, 5, 3, INT_MIN, 9},
            {1, 3, 9});

    runTest(2,
            {1, 2, 3},
            {1, 3});

    runTest(3,
            {},
            {});

    runTest(4,
            {5},
            {5});

    runTest(5,
            {-1, -2, -3, -4, -5, -6, -7},
            {-1, -2, -4});

    runTest(6,
            {10, 5, 15, 2, 7, 12, 20},
            {10, 15, 20});

    runTest(7,
            {1, 2, INT_MIN, 3, INT_MIN, 4},
            {1, 2, 3, 4});

    runTest(8,
            {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
            {1, 2, 3, 4});

    runTest(9,
            {0, -10, 10, -20, -5, 5, 20},
            {0, 10, 20});

    runTest(10,
            {100, 50, 150, 25, 75, 125, 175},
            {100, 150, 175});

    runTest(11,
            {8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7},
            {8, 12, 14, 7});

    runTest(12,
            {INT_MAX, 0, INT_MIN + 1, -100, 100},
            {INT_MAX, 100, 100});

    runTest(13,
            {-10, -20, -5, -30, -15, -8, -2},
            {-10, -5, -2});

    return 0;
}