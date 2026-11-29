#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <iomanip>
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
    vector<double> averageOfLevels(TreeNode *root)
    {
        vector<double> ans;

        if (root == NULL)
            return ans;

        queue<TreeNode *> q;
        q.push(root);
        q.push(NULL);

        double sum = 0;
        int count = 0;

        while (!q.empty())
        {
            TreeNode *curr = q.front();
            q.pop();

            if (curr != NULL)
            {
                sum += curr->val;
                count++;

                if (curr->left)
                    q.push(curr->left);

                if (curr->right)
                    q.push(curr->right);
            }

            if (!q.empty() && q.front() == NULL)
            {
                q.pop();
                ans.push_back(sum / count);
                sum = 0;
                count = 0;

                if(!q.empty())
                    q.push(NULL);
            }
        }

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

void printResult(vector<double> result)
{
    cout << fixed << setprecision(5) << "[";

    for (int i = 0; i < result.size(); i++)
    {
        cout << result[i];

        if (i < result.size() - 1)
            cout << ", ";
    }

    cout << "]\n";
}

void runTest(vector<int> arr, vector<double> expected)
{
    TreeNode *root = buildTree(arr);

    Solution sol;
    vector<double> result = sol.averageOfLevels(root);

    cout << "Input: ";
    for (int val : arr)
    {
        if (val == INT_MIN)
            cout << "null ";
        else
            cout << val << " ";
    }

    cout << "\nOutput:   ";
    printResult(result);

    cout << "Expected: ";
    printResult(expected);

    cout << "-----------------------------\n";
}

int main()
{
    // Test 1: LeetCode Example 1
    runTest(
        {3, 9, 20, INT_MIN, INT_MIN, 15, 7},
        {3.0, 14.5, 11.0});

    // Test 2: LeetCode Example 2
    runTest(
        {3, 9, 20, 15, 7},
        {3.0, 14.5, 11.0});

    // Test 3: Single node
    runTest(
        {1},
        {1.0});

    // Test 4: Complete binary tree
    runTest(
        {1, 2, 3, 4, 5, 6, 7},
        {1.0, 2.5, 5.5});

    // Test 5: Left-skewed tree
    runTest(
        {1, 2, INT_MIN, 3, INT_MIN, 4},
        {1.0, 2.0, 3.0, 4.0});

    // Test 6: Right-skewed tree
    runTest(
        {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4},
        {1.0, 2.0, 3.0, 4.0});

    // Test 7: Negative values
    runTest(
        {-10, -20, -5, -30, INT_MIN, INT_MIN, 0},
        {-10.0, -12.5, -15.0});

    // Test 8: Mixed positive and negative values
    runTest(
        {10, -5, 15, 20, -10, 5, 25},
        {10.0, 5.0, 10.0});

    // Test 9: Large integer values
    runTest(
        {2147483647, 2147483646, 2147483645},
        {2147483647.0, 2147483645.5});

    // Test 10: Unbalanced tree
    runTest(
        {1, 2, 3, 4, INT_MIN, INT_MIN, 5},
        {1.0, 2.5, 4.5});

    // Test 11: All nodes at a level
    runTest(
        {5, 3, 8, 2, 4, 7, 9},
        {5.0, 5.5, 5.5});

    // Test 12: Zero and negative values
    runTest(
        {0, -1, 1, -2, 2, -3, 3},
        {0.0, 0.0, 0.0});

    return 0;
}