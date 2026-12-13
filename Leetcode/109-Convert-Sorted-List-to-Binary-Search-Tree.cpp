#include <bits/stdc++.h>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;

    ListNode() : val(0), next(NULL) {}
    ListNode(int x) : val(x), next(NULL) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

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
    TreeNode *helper(vector<int> nums, int st, int end)
    {
        if (st > end)
            return NULL;

        int mid = st + (end - st) / 2;

        TreeNode *root = new TreeNode(nums[mid]);

        root->left = helper(nums, st, mid - 1);
        root->right = helper(nums, mid + 1, end);

        return root;
    }

    TreeNode *sortedListToBST(ListNode *head)
    {
        vector<int> nums;
        ListNode *temp = head;

        while (temp != NULL)
        {
            nums.push_back(temp->val);
            temp = temp->next;
        }

        return helper(nums, 0, nums.size() - 1);
    }
};

ListNode *buildList(vector<int> values)
{
    ListNode *head = NULL;
    ListNode *tail = NULL;

    for (int value : values)
    {
        ListNode *node = new ListNode(value);

        if (head == NULL)
        {
            head = node;
            tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
    }

    return head;
}

void deleteList(ListNode *head)
{
    while (head != NULL)
    {
        ListNode *temp = head;
        head = head->next;
        delete temp;
    }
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

int height(TreeNode *root)
{
    if (root == NULL)
        return 0;

    return 1 + max(height(root->left), height(root->right));
}

bool isHeightBalanced(TreeNode *root)
{
    if (root == NULL)
        return true;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (abs(leftHeight - rightHeight) > 1)
        return false;

    return isHeightBalanced(root->left) &&
           isHeightBalanced(root->right);
}

void inorder(TreeNode *root, vector<int> &values)
{
    if (root == NULL)
        return;

    inorder(root->left, values);
    values.push_back(root->val);
    inorder(root->right, values);
}

bool isCorrectBST(TreeNode *root, vector<int> expected)
{
    vector<int> actual;
    inorder(root, actual);
    return actual == expected;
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
    ListNode *head = buildList(values);

    Solution sol;
    TreeNode *root = sol.sortedListToBST(head);

    bool balanced = isHeightBalanced(root);
    bool correctBST = isCorrectBST(root, values);

    cout << "Test Case " << testNo << ": "
         << ((balanced && correctBST) ? "PASSED" : "FAILED")
         << "\nInput: ";

    if (values.empty())
        cout << "[]";
    else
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

    cout << "\nOutput: ";
    printTree(root);

    cout << "\nHeight Balanced: "
         << (balanced ? "Yes" : "No") << "\n\n";

    deleteList(head);
    deleteTree(root);
}

int main()
{
    runTest({}, 1);
    runTest({0}, 2);
    runTest({1, 2}, 3);
    runTest({1, 2, 3}, 4);
    runTest({1, 2, 3, 4}, 5);
    runTest({1, 2, 3, 4, 5}, 6);
    runTest({1, 2, 3, 4, 5, 6}, 7);
    runTest({1, 2, 3, 4, 5, 6, 7}, 8);
    runTest({-10, -3, 0, 5, 9}, 9);
    runTest({-100, -50, -10, 0, 10, 50, 100}, 10);
    runTest({2, 4, 6, 8, 10, 12, 14, 16}, 11);
    runTest({-8, -6, -4, -2, 0, 2, 4, 6, 8}, 12);

    return 0;
}