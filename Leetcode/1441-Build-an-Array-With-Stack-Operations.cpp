#include <iostream>
#include <vector>
#include <stack>
using namespace std;

vector<string> buildArray(vector<int> &target, int n)
{
    int i = 1;
    int idx = 0;
    stack<int> st;
    vector<string> ans;

    while (idx < target.size() && i <= n)
    {
        st.push(i);
        ans.push_back("Push");

        i++;
        if (st.top() != target[idx])
        {
            st.pop();
            ans.push_back("Pop");
            continue;
        }

        idx++;
    }

    return ans;
}

int main()
{
    vector<int> target = {1, 3};
    int n = 3;

    return 0;
}