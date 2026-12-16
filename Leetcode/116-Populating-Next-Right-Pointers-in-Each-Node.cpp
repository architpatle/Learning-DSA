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
        if (root == NULL || root->left == NULL)
            return NULL;

        queue<Node *> q;
        q.push(root);
        q.push(NULL);

        Node *prev = NULL;

        while (q.size() > 0)
        {
            Node *curr = q.front();
            q.pop();

            if (curr == NULL)
            {
                if (q.size() == 0)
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

// Build a perfect binary tree from level-order input.
Node *buildTree(vector<int> values)
{
    if (values.empty())
        return NULL;

    vector<Node *> nodes;

    for (int value : values)
        nodes.push_back(new Node(value));

    for (int i = 0; i < nodes.size(); i++)
    {
        int leftIndex = 2 * i + 1;
        int rightIndex = 2 * i + 2;

        if (leftIndex < nodes.size())
            nodes[i]->left = nodes[leftIndex];

        if (rightIndex < nodes.size())
            nodes[i]->right = nodes[rightIndex];
    }

    return nodes[0];
}

void printNextPointers(Node *root)
{
    Node *levelStart = root;

    while (levelStart != NULL)
    {
        Node *current = levelStart;

        while (current != NULL)
        {
            cout << current->val << " -> ";

            if (current->next != NULL)
                cout << current->next->val;
            else
                cout << "NULL";

            cout << "    ";
            current = current->next;
        }

        cout << endl;
        levelStart = levelStart->left;
    }
}

bool verifyNextPointers(Node *root)
{
    if (root == NULL)
        return true;

    queue<Node *> q;
    q.push(root);

    while (!q.empty())
    {
        int levelSize = q.size();
        Node *previous = NULL;

        for (int i = 0; i < levelSize; i++)
        {
            Node *current = q.front();
            q.pop();

            if (previous != NULL && previous->next != current)
                return false;

            previous = current;

            if (current->left)
                q.push(current->left);

            if (current->right)
                q.push(current->right);
        }

        // Last node of every level must point to NULL.
        if (previous != NULL && previous->next != NULL)
            return false;
    }

    return true;
}

void deleteTree(Node *root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void runTest(vector<int> values, int testNo)
{
    Node *root = buildTree(values);

    Solution sol;
    Node *result = sol.connect(root);

    bool passed = verifyNextPointers(result);

    cout << "Test Case " << testNo << ": "
         << (passed ? "PASSED" : "FAILED") << endl;

    cout << "Next Pointers:" << endl;
    printNextPointers(result);
    cout << endl;

    deleteTree(root);
}

int main()
{
    // Empty tree.
    runTest({}, 1);

    // Single node.
    runTest({1}, 2);

    // Perfect binary tree with 3 nodes.
    runTest({1, 2, 3}, 3);

    // Perfect binary tree with 7 nodes.
    runTest({1, 2, 3, 4, 5, 6, 7}, 4);

    // Perfect binary tree with 15 nodes.
    runTest({1, 2, 3, 4, 5, 6, 7,
             8, 9, 10, 11, 12, 13, 14, 15},
            5);

    // Negative values.
    runTest({0, -1, 1}, 6);

    // Mixed positive and negative values.
    runTest({10, -5, 20, -10, 0, 15, 25}, 7);

    // Perfect binary tree with 31 nodes.
    runTest({1, 2, 3, 4, 5, 6, 7,
             8, 9, 10, 11, 12, 13, 14, 15,
             16, 17, 18, 19, 20, 21, 22, 23,
             24, 25, 26, 27, 28, 29, 30, 31},
            8);

    return 0;
}