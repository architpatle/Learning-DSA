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
    vector<vector<int>> levelOrderBottom(TreeNode *root)
    {
        vector<vector<int>> ans;

        if (root == NULL)
            return ans;

        queue<TreeNode *> q;
        q.push(root);
        q.push(NULL);

        vector<int> subAns;

        while (!q.empty())
        {
            TreeNode *curr = q.front();
            q.pop();

            if (curr == NULL)
            {
                if (q.empty())
                {
                    ans.push_back(subAns);
                    break;
                }

                ans.push_back(subAns);
                subAns.clear();
                q.push(NULL);
            }
            else
            {
                subAns.push_back(curr->val);

                if (curr->left)
                    q.push(curr->left);

                if (curr->right)
                    q.push(curr->right);
            }
        }

        reverse(ans.begin(), ans.end());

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

void printResult(vector<vector<int>> result)
{
    cout << "[";
    for (int i = 0; i < result.size(); i++)
    {
        cout << "[";
        for (int j = 0; j < result[i].size(); j++)
        {
            cout << result[i][j];
            if (j + 1 < result[i].size())
                cout << ", ";
        }
        cout << "]";
        if (i + 1 < result.size())
            cout << ", ";
    }
    cout << "]";
}

void runTest(int testNo, vector<int> values, vector<vector<int>> expected)
{
    TreeNode *root = buildTree(values);

    Solution sol;
    vector<vector<int>> result = sol.levelOrderBottom(root);

    cout << "Test " << testNo << ": ";
    printResult(result);
    cout << " | Expected: ";
    printResult(expected);
    cout << (result == expected ? " | PASS" : " | FAIL") << endl;

    deleteTree(root);
}

int main()
{
    runTest(1,
            {3, 9, 20, INT_MIN, INT_MIN, 15, 7},
            {{15, 7}, {9, 20}, {3}});

    runTest(2,
            {1},
            {{1}});

    runTest(3,
            {},
            {});

    runTest(4,
            {1, 2, 3},
            {{2, 3}, {1}});

    runTest(5,
            {1, 2, 3, 4, 5, 6, 7},
            {{4, 5, 6, 7}, {2, 3}, {1}});

    runTest(6,
            {1, 2, INT_MIN, 3, INT_MIN, 4},
            {{4}, {3}, {2}, {1}});

    runTest(7,
            {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
            {{4}, {3}, {2}, {1}});

    runTest(8,
            {10, 5, 15, 2, 7, 12, 20},
            {{2, 7, 12, 20}, {5, 15}, {10}});

    runTest(9,
            {-1, -2, -3, -4, INT_MIN, INT_MIN, -5},
            {{-4, -5}, {-2, -3}, {-1}});

    runTest(10,
            {8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7},
            {{1, 3, 5, 7}, {2, 6, 10, 14}, {4, 12}, {8}});

    runTest(11,
            {1, 2, 3, INT_MIN, 4, 5, INT_MIN, INT_MIN, 6},
            {{6}, {4, 5}, {2, 3}, {1}});

    runTest(12,
            {0, -10, 10, -20, -5, 5, 20},
            {{-20, -5, 5, 20}, {-10, 10}, {0}});

    runTest(13,
            {5, 3, 8, 1, 4, 7, 9, INT_MIN, 2},
            {{2, 7, 9}, {1, 4, 8}, {3}, {5}});

    return 0;
}