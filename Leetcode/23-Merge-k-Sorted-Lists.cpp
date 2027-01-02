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

class Solution
{
public:
    ListNode *mergeKLists(vector<ListNode *> &lists)
    {
        vector<int> merged;

        for (int i = 0; i < lists.size(); i++)
        {
            ListNode *temp = lists[i];

            while (temp != NULL)
            {
                merged.push_back(temp->val);

                temp = temp->next;
            }
        }

        sort(merged.begin(), merged.end());

        ListNode *dummy = new ListNode(-1);
        ListNode *tail = dummy->next;

        int idx = 0;
        while (idx < merged.size())
        {
            tail->next = new ListNode(merged[idx]);
            tail = tail->next;

            idx++;
        }

        ListNode *head = dummy->next;
        delete dummy;

        return head;
    }
};

ListNode *buildLinkedList(vector<int> values)
{
    ListNode *dummy = new ListNode(-1);
    ListNode *tail = dummy;

    for (int val : values)
    {
        tail->next = new ListNode(val);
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

void printVector(vector<int> values)
{
    cout << "[";

    for (int i = 0; i < values.size(); i++)
    {
        cout << values[i];

        if (i < values.size() - 1)
            cout << ", ";
    }

    cout << "]";
}

void runTest(int testNo, vector<vector<int>> input,
             vector<int> expected)
{

    vector<ListNode *> lists;

    for (int i = 0; i < input.size(); i++)
    {
        lists.push_back(buildLinkedList(input[i]));
    }

    Solution sol;
    ListNode *result = sol.mergeKLists(lists);

    cout << "Test Case " << testNo << ":\n";

    cout << "Input    : ";
    cout << "[";

    for (int i = 0; i < input.size(); i++)
    {
        printVector(input[i]);

        if (i < input.size() - 1)
            cout << ", ";
    }

    cout << "]\n";

    cout << "Output   : ";
    printVector(listToVector(result));

    cout << "\nExpected : ";
    printVector(expected);

    cout << "\n-------------------------\n";

    for (ListNode *node : lists)
        deleteList(node);

    deleteList(result);
}

int main()
{

    // 1. Standard example
    runTest(1,
            {{1, 4, 5}, {1, 3, 4}, {2, 6}},
            {1, 1, 2, 3, 4, 4, 5, 6});

    // 2. No linked lists
    runTest(2,
            {},
            {});

    // 3. One empty linked list
    runTest(3,
            {{}},
            {});

    // 4. Multiple empty linked lists
    runTest(4,
            {{}, {}, {}},
            {});

    // 5. Only one non-empty list
    runTest(5,
            {{1, 2, 3, 4, 5}},
            {1, 2, 3, 4, 5});

    // 6. Lists containing negative values
    runTest(6,
            {{-10, -5, 0}, {-8, -3, 2}, {-6, -1, 3}},
            {-10, -8, -6, -5, -3, -1, 0, 2, 3});

    // 7. Duplicate values
    runTest(7,
            {{1, 1, 1}, {1, 1}, {1, 1, 1}},
            {1, 1, 1, 1, 1, 1, 1, 1});

    // 8. Different list lengths
    runTest(8,
            {{1}, {2, 3, 4, 5}, {6, 7}},
            {1, 2, 3, 4, 5, 6, 7});

    // 9. Lists with non-overlapping ranges
    runTest(9,
            {{1, 2}, {5, 6}, {9, 10}},
            {1, 2, 5, 6, 9, 10});

    // 10. Reverse ordering between lists
    runTest(10,
            {{7, 8, 9}, {4, 5, 6}, {1, 2, 3}},
            {1, 2, 3, 4, 5, 6, 7, 8, 9});

    // 11. Single-element lists
    runTest(11,
            {{5}, {1}, {9}, {-2}, {3}},
            {-2, 1, 3, 5, 9});

    // 12. Mixed negative and positive values
    runTest(12,
            {{-5, 0, 5}, {-4, 1, 6}, {-3, 2, 7}},
            {-5, -4, -3, 0, 1, 2, 5, 6, 7});

    // 13. Multiple lists with repeated values
    runTest(13,
            {{-10, -10, 0}, {-10, 0, 0}, {0, 10, 10}},
            {-10, -10, -10, 0, 0, 0, 0, 10, 10});

    return 0;
}