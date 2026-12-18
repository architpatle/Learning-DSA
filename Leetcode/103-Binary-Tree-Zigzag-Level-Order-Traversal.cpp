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
    vector<vector<int>> zigzagLevelOrder(TreeNode *root)
    {
        vector<vector<int>> ans;

        if (root == NULL)
            return ans;

        queue<TreeNode *> q;
        q.push(root);
        q.push(NULL);

        vector<int> subAns;
        bool isReversed = false;

        while (q.size() > 0)
        {
            TreeNode *curr = q.front();
            q.pop();

            if (curr == NULL)
            {
                if (q.empty())
                {
                    if (isReversed)
                    {
                        reverse(subAns.begin(), subAns.end());
                        ans.push_back(subAns);
                    }
                    else
                    {
                        ans.push_back(subAns);
                    }
                    break;
                }

                if (isReversed)
                {
                    reverse(subAns.begin(), subAns.end());
                    ans.push_back(subAns);
                    isReversed = false;
                }
                else
                {
                    ans.push_back(subAns);
                    isReversed = true;
                }
                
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

        return ans;
    }
};

// Build binary tree using level-order input.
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
    vector<vector<int>> result = sol.zigzagLevelOrder(root);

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
            {{3}, {20, 9}, {15, 7}});

    runTest(2,
            {1},
            {{1}});

    runTest(3,
            {},
            {});

    runTest(4,
            {1, 2, 3},
            {{1}, {3, 2}});

    runTest(5,
            {1, 2, 3, 4, 5, 6, 7},
            {{1}, {3, 2}, {4, 5, 6, 7}});

    runTest(6,
            {1, 2, 3, INT_MIN, 4, INT_MIN, 5},
            {{1}, {3, 2}, {4, 5}});

    runTest(7,
            {1, 2, INT_MIN, 3, INT_MIN, 4},
            {{1}, {2}, {3}, {4}});

    runTest(8,
            {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
            {{1}, {2}, {3}, {4}});

    runTest(9,
            {10, 5, 15, 2, 7, 12, 20},
            {{10}, {15, 5}, {2, 7, 12, 20}});

    runTest(10,
            {-1, -2, -3, -4, INT_MIN, INT_MIN, -5},
            {{-1}, {-3, -2}, {-4, -5}});

    runTest(11,
            {8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7},
            {{8}, {12, 4}, {2, 6, 10, 14}, {7, 5, 3, 1}});

    runTest(12,
            {1, 2, 3, INT_MIN, 4, 5, INT_MIN, INT_MIN, 6},
            {{1}, {3, 2}, {4, 5}, {6}});

    runTest(13,
            {0, -10, 10, -20, -5, 5, 20},
            {{0}, {10, -10}, {-20, -5, 5, 20}});

    runTest(14,
            {5, 3, 8, 1, 4, 7, 9, INT_MIN, 2},
            {{5}, {8, 3}, {1, 4, 7, 9}, {2}});

    return 0;
}