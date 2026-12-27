#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

vector<int> toggleLightBulbs(vector<int> &bulbs)
{
    unordered_map<int, bool> m;

    for (int val : bulbs)
    {
        if (m.find(val) == m.end())
        {
            m[val] = true;
        }
        else
        {
            if (m[val] == false)
            {
                m[val] = true;
            }
            else
            {
                m[val] = false;
            }
        }
    }

    vector<int> ans;
    for (auto it : m)
    {
        if (it.second == true)
            ans.push_back(it.first);
    }

    sort(ans.begin(), ans.end());

    return ans;
}

int main()
{
    vector<int> bulbs = {10, 30, 20, 10};

    vector<int> ans = toggleLightBulbs(bulbs);

    for (int val : ans)
    {
        cout << val << " ";
    }

    return 0;
}