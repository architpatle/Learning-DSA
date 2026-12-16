
#include <iostream>
using namespace std;

struct Node
{
    int val;
    Node *left;
    Node *right;

    Node(int x)
    {
        val = x;
        left = NULL;
        right = NULL;
    }
};

class Solution
{
public:
    Node *rightMostInLeftSubTree(Node *root){
        Node* ans;

        while(root!= NULL){
            ans = root;
            root = root->right;
        }

        return ans;
    }

    Node *leftMostInRightSubTree(Node *root){
        Node* ans;

        while(root!= NULL){
            ans = root;
            root = root->left;
        }

        return ans;
    }

    void findPreSuc(Node *root, Node *&pre, Node *&suc, int key)
    {
        Node *curr = root;
        Node *pred = NULL;
        Node *succ = NULL;

        while (curr != NULL)
        {
            if (key < root->val)
            {
                succ = curr;
                curr = curr->left;
            }
            else if (key > root->val)
            {
                pred = curr;
                curr = curr->right;
            }
            else
            {
                if (curr->left)
                {
                    pred = rightMostInLeftSubTree(curr->left);
                }
                if (curr->right)
                {
                    succ = leftMostInRightSubTree(curr->right);
                }

                break;
            }
        }
    }
};

// Insert a node into BST
Node *insert(Node *root, int val)
{
    if (root == NULL)
        return new Node(val);

    if (val < root->val)
        root->left = insert(root->left, val);
    else if (val > root->val)
        root->right = insert(root->right, val);

    return root;
}

int main()
{
    Node *root = NULL;

    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter BST elements: ";
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        root = insert(root, x);
    }

    int val;
    cout << "Enter val: ";
    cin >> val;

    Node *pre = NULL;
    Node *suc = NULL;

    Solution obj;
    obj.findPreSuc(root, pre, suc, val);

    cout << "Inorder Predecessor: ";
    if (pre != NULL)
        cout << pre->val << endl;
    else
        cout << "NULL" << endl;

    cout << "Inorder Successor: ";
    if (suc != NULL)
        cout << suc->val << endl;
    else
        cout << "NULL" << endl;

    return 0;
}
