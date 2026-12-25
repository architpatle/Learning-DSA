#include <bits/stdc++.h>
using namespace std;

/**
 * Definition for singly-linked list.
 */
struct ListNode
{
    int val;
    ListNode *next;

    ListNode() : val(0), next(NULL) {}
    ListNode(int x) : val(x), next(NULL) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution
{
public:
    stack<int> st1;
    stack<int> st2;
    stack<int> st3;

    ListNode *buildLinkedList()
    {
        ListNode *temp = new ListNode(-1);
        ListNode *tail = temp;

        while (!st3.empty())
        {

            tail->next = new ListNode(st3.top());
            st3.pop();

            tail = tail->next;
        }

        ListNode *head = temp->next;
        delete temp;

        return head;
    }

    ListNode *addTwoNumbers(ListNode *l1, ListNode *l2)
    {
        ListNode *temp = l1;
        while (temp != NULL)
        {
            st1.push(temp->val);
            temp = temp->next;
        }

        temp = l2;
        while (temp != NULL)
        {
            st2.push(temp->val);
            temp = temp->next;
        }

        int carry = 0;
        while (!st1.empty() || !st2.empty() || carry)
        {
            int a = 0;
            int b = 0;

            if (!st1.empty())
            {
                a = st1.top();
                st1.pop();
            }

            if (!st2.empty())
            {
                b = st2.top();
                st2.pop();
            }

            int currSum = a + b + carry;

            carry = currSum / 10;
            st3.push(currSum % 10);
        }

        return buildLinkedList();
    }
};

ListNode *buildList(vector<int> values)
{
    ListNode *dummy = new ListNode(-1);
    ListNode *tail = dummy;

    for (int value : values)
    {
        tail->next = new ListNode(value);
        tail = tail->next;
    }

    ListNode *head = dummy->next;
    delete dummy;

    return head;
}

void deleteList(ListNode *head)
{
    while (head)
    {
        ListNode *temp = head;
        head = head->next;
        delete temp;
    }
}

vector<int> listToVector(ListNode *head)
{
    vector<int> result;

    while (head)
    {
        result.push_back(head->val);
        head = head->next;
    }

    return result;
}

void printList(ListNode *head)
{
    while (head)
    {
        cout << head->val;
        if (head->next)
            cout << " -> ";
        head = head->next;
    }
    cout << endl;
}

void runTest(
    int testNo,
    vector<int> num1,
    vector<int> num2,
    vector<int> expected)
{
    ListNode *l1 = buildList(num1);
    ListNode *l2 = buildList(num2);

    Solution sol;
    ListNode *result = sol.addTwoNumbers(l1, l2);

    vector<int> actual = listToVector(result);

    cout << "Test " << testNo << ": ";
    printList(result);

    cout << "Expected: ";
    for (int i = 0; i < expected.size(); i++)
    {
        cout << expected[i];
        if (i + 1 < expected.size())
            cout << " -> ";
    }
    cout << endl;

    cout << (actual == expected ? "PASS" : "FAIL") << endl;
    cout << "--------------------------" << endl;

    deleteList(l1);
    deleteList(l2);
    deleteList(result);
}

int main()
{
    runTest(1, {7, 2, 4, 3}, {5, 6, 4}, {7, 8, 0, 7});

    runTest(2, {2, 4, 3}, {5, 6, 4}, {8, 0, 7});

    runTest(3, {0}, {0}, {0});

    runTest(4, {9}, {1}, {1, 0});

    runTest(5, {1}, {9, 9, 9}, {1, 0, 0, 0});

    runTest(6, {9, 9, 9}, {1}, {1, 0, 0, 0});

    runTest(7, {1, 2, 3}, {4, 5, 6}, {5, 7, 9});

    runTest(8, {9, 9, 9}, {9, 9, 9}, {1, 9, 9, 8});

    runTest(9, {1, 0, 0, 0}, {9, 9, 9}, {1, 9, 9, 9});

    runTest(10, {5, 0, 0}, {5, 0, 0}, {1, 0, 0, 0});

    runTest(11, {8, 9, 9, 9}, {1}, {9, 0, 0, 0});

    runTest(12, {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1},
            {6, 6, 6, 6, 6});

    runTest(13, {9, 8, 7, 6, 5}, {1, 2, 3, 4, 5},
            {1, 1, 1, 1, 0});

    return 0;
}