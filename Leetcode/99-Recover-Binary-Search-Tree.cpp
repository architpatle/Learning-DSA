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
    TreeNode *prev = NULL;
    TreeNode *first = NULL;
    TreeNode *second = NULL;

    void inorder(TreeNode *root)
    {
        if (root == NULL)
            return;

        inorder(root->left);

        if (prev != NULL && prev->val > root->val)
        {
            if (first == NULL)
            {
                first = prev;
            }
            second = root;
        }

        prev = root;

        inorder(root->right);
    }

    void recoverTree(TreeNode *root)
    {
        inorder(root);
        swap(first->val, second->val);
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

void inorderTraversal(TreeNode *root, vector<int> &result)
{
    if (root == NULL)
        return;

    inorderTraversal(root->left, result);
    result.push_back(root->val);
    inorderTraversal(root->right, result);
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

void printInorder(TreeNode *root)
{
    vector<int> result;
    inorderTraversal(root, result);

    cout << "[";
    for (int i = 0; i < result.size(); i++)
    {
        cout << result[i];
        if (i + 1 < result.size())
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

void runTest(vector<int> values, int testNo)
{
    TreeNode *root = buildTree(values);

    cout << "Test Case " << testNo << endl;
    cout << "Before Recovery: ";
    printInorder(root);

    // Fresh Solution object for every test case.
    Solution sol;
    sol.recoverTree(root);

    bool valid = isValidBST(root, LLONG_MIN, LLONG_MAX);

    cout << "\nAfter Recovery:  ";
    printInorder(root);

    cout << "\nResult: " << (valid ? "PASSED" : "FAILED")
         << " | Valid BST: " << (valid ? "Yes" : "No")
         << "\n\n";

    deleteTree(root);
}

int main()
{
    // Adjacent swapped nodes.
    runTest({3, 1, 4, INT_MIN, INT_MIN, 2}, 1);

    // Non-adjacent swapped nodes.
    runTest({3, 1, 4, INT_MIN, INT_MIN, 2}, 2);

    // Swapped root and leaf.
    runTest({1, 3, INT_MIN, INT_MIN, 2}, 3);

    // Swapped nodes in opposite subtrees.
    runTest({6, 3, 8, 1, 4, 7, 9}, 4);

    // Swapped nodes in the left subtree.
    runTest({10, 5, 15, 2, 7, 12, 20}, 5);

    // Swapped nodes in the right subtree.
    runTest({10, 5, 15, 2, 7, 12, 20}, 6);

    // Swapped nodes in a larger BST.
    runTest({8, 4, 12, 2, 6, 10, 14}, 7);

    // Swapped nodes in a skewed BST.
    runTest({4, 3, INT_MIN, 2, INT_MIN, 1}, 8);

    // Swapped nodes in another skewed BST.
    runTest({1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4}, 9);

    // Negative and positive values.
    runTest({0, -5, 5, -10, -2, 2, 10}, 10);

    // Larger values.
    runTest({100, 50, 150, 25, 75, 125, 175}, 11);

    // Includes INT_MAX and INT_MIN as actual node values.
    // These require a separate builder because INT_MIN is used as NULL above.
    TreeNode *root = new TreeNode(0);
    root->left = new TreeNode(INT_MAX);
    root->right = new TreeNode(INT_MIN);
    swap(root->left->val, root->right->val);

    cout << "Test Case 12" << endl;
    cout << "Before Recovery: ";
    printInorder(root);

    Solution sol;
    sol.recoverTree(root);

    bool valid = isValidBST(root, LLONG_MIN, LLONG_MAX);

    cout << "\nAfter Recovery:  ";
    printInorder(root);
    cout << "\nResult: " << (valid ? "PASSED" : "FAILED") << "\n\n";

    deleteTree(root);

    return 0;
}