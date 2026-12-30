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
    queue<int> q1;
    queue<int> q2;
    queue<int> q;

    ListNode *buildList()
    {
        ListNode *dummy = new ListNode(-1);
        ListNode* tail = dummy;

        while(!q.empty()){
            tail->next = new ListNode(q.front());
            q.pop();
            tail = tail->next;
        }

        ListNode *head = dummy->next;
        delete dummy;

        return head;
    }

    ListNode *addTwoNumbers(ListNode *l1, ListNode *l2)
    {
        ListNode *temp = l1;

        while(temp != NULL){
            q1.push(temp->val);
            temp = temp -> next;
        }

        temp = l2;

        while(temp != NULL){
            q2.push(temp->val);
            temp = temp-> next;
        }

        int carry = 0;
        while( !q1.empty() || !q2.empty() || carry){
            int a = 0, b = 0;

            if(!q1.empty()){
                a = q1.front();
                q1.pop();
            }

            if(!q2.empty()){
                b = q2.front();
                q2.pop();
            }

            int currSum = a + b + carry;
            carry = currSum / 10;
            q.push(currSum % 10);
        }

        return buildList();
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

void runTest(int testNo, vector<int> num1, vector<int> num2,
             vector<int> expected)
{
    ListNode *l1 = buildLinkedList(num1);
    ListNode *l2 = buildLinkedList(num2);

    Solution sol;
    ListNode *result = sol.addTwoNumbers(l1, l2);

    cout << "Test Case " << testNo << ":\n";

    cout << "List 1   : ";
    for (int x : num1)
        cout << x << " ";

    cout << "\nList 2   : ";
    for (int x : num2)
        cout << x << " ";

    cout << "\nOutput   : ";
    vector<int> output = listToVector(result);
    for (int x : output)
        cout << x << " ";

    cout << "\nExpected : ";
    for (int x : expected)
        cout << x << " ";

    cout << "\n-------------------------\n";

    deleteList(l1);
    deleteList(l2);
    deleteList(result);
}

int main()
{

    // 1. Standard example: 342 + 465 = 807
    runTest(1, {2, 4, 3}, {5, 6, 4}, {7, 0, 8});

    // 2. Different list lengths: 99 + 1 = 100
    runTest(2, {9, 9}, {1}, {0, 0, 1});

    // 3. Both numbers are zero
    runTest(3, {0}, {0}, {0});

    // 4. Single-digit addition
    runTest(4, {2}, {3}, {5});

    // 5. Carry across every digit
    runTest(5, {9, 9, 9}, {1}, {0, 0, 0, 1});

    // 6. No carry required
    runTest(6, {1, 2, 3}, {4, 5, 6}, {5, 7, 9});

    // 7. Unequal lengths
    runTest(7, {5, 6}, {4, 3, 2}, {9, 9, 2});

    // 8. Carry in the middle
    runTest(8, {5, 5, 5}, {5, 5, 5}, {0, 1, 1, 1});

    // 9. Result has an extra digit
    runTest(9, {9, 9, 9}, {9, 9, 9}, {8, 9, 9, 1});

    // 10. One list contains zero
    runTest(10, {0}, {7, 8, 9}, {7, 8, 9});

    // 11. Different lengths with carry
    runTest(11, {8, 9}, {7, 9, 9}, {5, 9, 0, 1});

    // 12. Larger numbers
    runTest(12, {9, 8, 7, 6, 5}, {1, 2, 3, 4, 5}, {0, 1, 1, 1, 1, 1});

    // 13. Maximum carry chain
    runTest(13, {9, 9, 9, 9, 9}, {1}, {0, 0, 0, 0, 0, 1});

    return 0;
}