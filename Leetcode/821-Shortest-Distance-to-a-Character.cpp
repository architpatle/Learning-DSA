#include <iostream>
#include <vector>
using namespace std;

vector<int> shortestToChar(string s, char c)
{
    vector<int> ans;
    for (int i = 0; i < s.size(); i++)
    {
        int minDis = INT32_MAX;

        for (int j = 0; j < s.size(); j++)
        {
            if (s[j] == c)
                minDis = min(minDis, abs(j - i));
        }
        ans.push_back(minDis);
    }

    return ans;
}

int main()
{
    string s = "loveleetcode";
    char c = 'e';

    vector<int> ans = shortestToChar(s, c);
    for (int val : ans)
    {
        cout << val << " ";
    }

    return 0;
}