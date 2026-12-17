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

class BSTIterator
{
public:
    stack<TreeNode *> st;

    void storeLeftNodes(TreeNode *root)
    {
        while (root != NULL)
        {
            st.push(root);
            root = root->left;
        }
    }

    BSTIterator(TreeNode *root)
    {
        storeLeftNodes(root);
    }

    int next()
    {
        TreeNode *ans = st.top();
        st.pop();

        storeLeftNodes(ans->right);

        return ans->val;
    }

    bool hasNext()
    {
        return st.size() > 0;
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

    BSTIterator iterator(root);
    vector<int> result;

    while (iterator.hasNext())
    {
        result.push_back(iterator.next());
    }

    bool passed = (result == expected);

    cout << "Test Case " << testNo << ": "
         << (passed ? "PASSED" : "FAILED") << endl;

    cout << "Expected: [";
    for (int i = 0; i < expected.size(); i++)
    {
        cout << expected[i];
        if (i + 1 < expected.size())
            cout << ", ";
    }

    cout << "]\nGot:      [";
    for (int i = 0; i < result.size(); i++)
    {
        cout << result[i];
        if (i + 1 < result.size())
            cout << ", ";
    }
    cout << "]\n\n";

    deleteTree(root);
}

int main()
{
    // Test Case 1: Example BST.
    runTest(
        {7, 3, 15, INT_MIN, INT_MIN, 9, 20},
        {3, 7, 9, 15, 20},
        1);

    // Test Case 2: Single node.
    runTest(
        {1},
        {1},
        2);

    // Test Case 3: Left-skewed BST.
    runTest(
        {5, 4, INT_MIN, 3, INT_MIN, 2, INT_MIN, 1},
        {1, 2, 3, 4, 5},
        3);

    // Test Case 4: Right-skewed BST.
    runTest(
        {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4, INT_MIN, 5},
        {1, 2, 3, 4, 5},
        4);

    // Test Case 5: Balanced BST.
    runTest(
        {8, 4, 12, 2, 6, 10, 14},
        {2, 4, 6, 8, 10, 12, 14},
        5);

    // Test Case 6: BST with zero.
    runTest(
        {5, 3, 7, 0, 4, 6, 8},
        {0, 3, 4, 5, 6, 7, 8},
        6);

    // Test Case 7: Larger BST.
    runTest(
        {20, 10, 30, 5, 15, 25, 35, 2, 7, 12, 18},
        {2, 5, 7, 10, 12, 15, 18, 20, 25, 30, 35},
        7);

    // Test Case 8: Negative and positive values.
    runTest(
        {0, -5, 5, -10, -2, 2, 10},
        {-10, -5, -2, 0, 2, 5, 10},
        8);

    return 0;
}