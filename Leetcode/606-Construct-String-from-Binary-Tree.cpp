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
    string tree2str(TreeNode *root)
    {
        if (root == NULL)
            return "";

        string str = to_string(root->val);

        if (root->left || root->right)
        {
            str += "(";
            str += tree2str(root->left);
            str += ")";
        }

        if (root->right)
        {
            str += "(";
            str += tree2str(root->right);
            str += ")";
        }

        return str;
    }
};

// Builds a binary tree using compact level-order representation.
// INT_MIN represents a NULL node.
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

void runTest(int testNo, vector<int> values, string expected)
{
    TreeNode *root = buildTree(values);

    Solution sol;
    string result = sol.tree2str(root);

    cout << "Test Case " << testNo << ":\n";
    cout << "Output   : " << result << "\n";
    cout << "Expected : " << expected << "\n";
    cout << "-------------------------\n";

    deleteTree(root);
}

int main()
{

    runTest(1,
            {1, 2, 3, 4},
            "1(2(4))(3)");

    runTest(2,
            {1, 2, 3, INT_MIN, 4},
            "1(2()(4))(3)");

    runTest(3,
            {1, INT_MIN, 2, 3},
            "1()(2(3))");

    runTest(4,
            {1},
            "1");

    runTest(5,
            {-1, 2, 3},
            "-1(2)(3)");

    runTest(6,
            {1, 2, INT_MIN, 3},
            "1(2(3))");

    runTest(7,
            {1, INT_MIN, 2},
            "1()(2)");

    runTest(8,
            {1, 2, 3, 4, 5, 6, 7},
            "1(2(4)(5))(3(6)(7))");

    runTest(9,
            {10, 5, 15, INT_MIN, 7, 12, 20},
            "10(5()(7))(15(12)(20))");

    runTest(10,
            {5, 3, 8, 1, INT_MIN, INT_MIN, 9},
            "5(3(1))(8()(9))");

    runTest(11,
            {-10, -20, -30, INT_MIN, -15},
            "-10(-20()(-15))(-30)");

    runTest(12,
            {100, 50, 150, 25, 75, 125, 175},
            "100(50(25)(75))(150(125)(175))");

    return 0;
}