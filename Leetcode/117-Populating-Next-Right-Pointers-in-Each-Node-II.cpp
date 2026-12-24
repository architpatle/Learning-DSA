#include <bits/stdc++.h>
using namespace std;

class Node
{
public:
    int val;
    Node *left;
    Node *right;
    Node *next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node *_left, Node *_right, Node *_next)
        : val(_val), left(_left), right(_right), next(_next) {}
};

class Solution
{
public:
    Node *connect(Node *root)
    {
        if (root == NULL)
            return root;

        queue<Node *> q;
        q.push(root);
        q.push(NULL);

        Node *prev = NULL;

        while (!q.empty())
        {
            Node *curr = q.front();
            q.pop();

            if (curr == NULL)
            {
                if (q.empty())
                {
                    break;
                }

                q.push(NULL);
            }
            else
            {
                if (curr->left)
                    q.push(curr->left);

                if (curr->right)
                    q.push(curr->right);

                if (prev != NULL)
                    prev->next = curr;
            }

            prev = curr;
        }

        return root;
    }
};

// Build binary tree using compact level-order input.
// Use INT_MIN to represent NULL.
Node *buildTree(vector<int> values)
{
    if (values.empty() || values[0] == INT_MIN)
        return NULL;

    Node *root = new Node(values[0]);
    queue<Node *> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < values.size())
    {
        Node *curr = q.front();
        q.pop();

        if (i < values.size() && values[i] != INT_MIN)
        {
            curr->left = new Node(values[i]);
            q.push(curr->left);
        }
        i++;

        if (i < values.size() && values[i] != INT_MIN)
        {
            curr->right = new Node(values[i]);
            q.push(curr->right);
        }
        i++;
    }

    return root;
}

void deleteTree(Node *root)
{
    if (!root)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Print each level by following next pointers.
void printNextPointers(Node *root)
{
    Node *levelStart = root;

    while (levelStart)
    {
        Node *curr = levelStart;

        while (curr)
        {
            cout << curr->val << " -> ";
            curr = curr->next;
        }

        cout << "NULL" << endl;

        if (levelStart->left)
            levelStart = levelStart->left;
        else if (levelStart->right)
            levelStart = levelStart->right;
        else
        {
            Node *temp = levelStart->next;
            while (temp && !temp->left && !temp->right)
                temp = temp->next;

            if (!temp)
                levelStart = NULL;
            else if (temp->left)
                levelStart = temp->left;
            else
                levelStart = temp->right;
        }
    }
}

// Verify that every node points to the next node in its level.
bool verifyNextPointers(Node *root)
{
    if (!root)
        return true;

    queue<Node *> q;
    q.push(root);

    while (!q.empty())
    {
        int levelSize = q.size();
        Node *prev = NULL;

        for (int i = 0; i < levelSize; i++)
        {
            Node *curr = q.front();
            q.pop();

            if (prev && prev->next != curr)
                return false;

            prev = curr;

            if (curr->left)
                q.push(curr->left);
            if (curr->right)
                q.push(curr->right);
        }

        if (prev && prev->next != NULL)
            return false;
    }

    return true;
}

void runTest(int testNo, vector<int> values)
{
    Node *root = buildTree(values);

    Solution sol;
    sol.connect(root);

    bool passed = verifyNextPointers(root);

    cout << "Test " << testNo << ": "
         << (passed ? "PASS" : "FAIL") << endl;

    printNextPointers(root);
    cout << endl;

    deleteTree(root);
}

int main()
{
    runTest(1, {1, 2, 3, 4, 5, INT_MIN, 7});

    runTest(2, {1, 2, 3, 4, 5, 6, 7});

    runTest(3, {1});

    runTest(4, {});

    runTest(5, {1, 2, 3, INT_MIN, 5, INT_MIN, 7});

    runTest(6, {1, 2, 3, 4, INT_MIN, INT_MIN, 5});

    runTest(7, {10, 5, 15, INT_MIN, 7, INT_MIN, 20});

    runTest(8, {1, 2, INT_MIN, 3, INT_MIN, 4, INT_MIN, 5});

    runTest(9, {1, INT_MIN, 2, INT_MIN, 3, INT_MIN, 4});

    runTest(10, {0, -1, 1, -2, INT_MIN, INT_MIN, 2});

    runTest(11, {8, 4, 12, 2, INT_MIN, 10, 14, INT_MIN, 3});

    runTest(12, {5, 3, 8, 1, 4, 7, 9, INT_MIN, 2, INT_MIN, INT_MIN, 6});

    runTest(13, {1, 2, 3, 4, INT_MIN, INT_MIN, 5, 6, INT_MIN, INT_MIN, 7});

    return 0;
}