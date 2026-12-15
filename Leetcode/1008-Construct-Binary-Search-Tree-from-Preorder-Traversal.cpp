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
    TreeNode *helper(vector<int> &preorder, int &i, int bound)
    {
        if (i >= preorder.size() || preorder[i] > bound)
            return NULL;

        TreeNode *root = new TreeNode(preorder[i++]);
        root->left = helper(preorder, i, root->val);
        root->right = helper(preorder, i, bound);

        return root;
    }

    TreeNode *bstFromPreorder(vector<int> &preorder)
    {
        int i = 0;
        return helper(preorder, i, INT_MAX);
    }
};

void preorderTraversal(TreeNode *root, vector<int> &result)
{
    if (root == NULL)
        return;

    result.push_back(root->val);
    preorderTraversal(root->left, result);
    preorderTraversal(root->right, result);
}

void inorderTraversal(TreeNode *root, vector<int> &result)
{
    if (root == NULL)
        return;

    inorderTraversal(root->left, result);
    result.push_back(root->val);
    inorderTraversal(root->right, result);
}

void printTree(TreeNode *root)
{
    if (root == NULL)
    {
        cout << "[]";
        return;
    }

    queue<TreeNode *> q;
    q.push(root);

    vector<string> result;

    while (!q.empty())
    {
        TreeNode *current = q.front();
        q.pop();

        if (current == NULL)
        {
            result.push_back("null");
            continue;
        }

        result.push_back(to_string(current->val));
        q.push(current->left);
        q.push(current->right);
    }

    while (!result.empty() && result.back() == "null")
        result.pop_back();

    cout << "[";

    for (int i = 0; i < result.size(); i++)
    {
        cout << result[i];
        if (i + 1 < result.size())
            cout << ", ";
    }

    cout << "]";
}

bool isValidBST(TreeNode *root, long long lower, long long upper)
{
    if (root == NULL)
        return true;

    if (root->val <= lower || root->val >= upper)
        return false;

    return isValidBST(root->left, lower, root->val) &&
           isValidBST(root->right, root->val, upper);
}

void deleteTree(TreeNode *root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void runTest(vector<int> preorder, int testNo)
{
    Solution sol;
    TreeNode *root = sol.bstFromPreorder(preorder);

    vector<int> actualPreorder;
    vector<int> actualInorder;

    preorderTraversal(root, actualPreorder);
    inorderTraversal(root, actualInorder);

    vector<int> expectedInorder = preorder;
    sort(expectedInorder.begin(), expectedInorder.end());

    bool preorderCorrect = (actualPreorder == preorder);
    bool inorderCorrect = (actualInorder == expectedInorder);
    bool validBST = isValidBST(root, LLONG_MIN, LLONG_MAX);

    bool passed = preorderCorrect && inorderCorrect && validBST;

    cout << "Test Case " << testNo << ": "
         << (passed ? "PASSED" : "FAILED") << endl;

    cout << "Input Preorder: [";
    for (int i = 0; i < preorder.size(); i++)
    {
        cout << preorder[i];
        if (i + 1 < preorder.size())
            cout << ", ";
    }
    cout << "]" << endl;

    cout << "Constructed Tree: ";
    printTree(root);

    cout << "\nPreorder Correct: "
         << (preorderCorrect ? "Yes" : "No");

    cout << "\nInorder Correct: "
         << (inorderCorrect ? "Yes" : "No");

    cout << "\nValid BST: "
         << (validBST ? "Yes" : "No") << "\n\n";

    deleteTree(root);
}

int main()
{
    runTest({8, 5, 1, 7, 10, 12}, 1);
    runTest({1, 3}, 2);
    runTest({10}, 3);
    runTest({10, 5, 1, 7, 40, 50}, 4);
    runTest({5, 3, 2, 4, 8, 7, 9}, 5);
    runTest({10, 20, 30, 40, 50}, 6);
    runTest({50, 40, 30, 20, 10}, 7);
    runTest({15, 10, 5, 12, 20, 18, 25}, 8);
    runTest({100, 50, 25, 75, 150, 125, 175}, 9);
    runTest({30, 20, 10, 25, 40, 35, 50}, 10);
    runTest({7, 4, 2, 6, 9, 8, 12}, 11);
    runTest({500, 250, 125, 375, 750, 625, 875}, 12);

    return 0;
}