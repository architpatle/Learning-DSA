#include <iostream>
#include <unordered_map>
#include <unordered_set>
using namespace std;

bool isIsomorphic(string s, string t)
{
    unordered_map<char, char> m;
    unordered_set<char> set;

    for (int i = 0; i < s.size(); i++)
    {
        if (m.find(s[i]) != m.end())
        {
            if (m[s[i]] != t[i])
                return false;
        }
        else
        {
            if (set.find(t[i]) != set.end())
                return false;

            m[s[i]] = t[i];
            set.insert(t[i]);
        }
    }

    return true;
}

int main()
{

    string s = "egg";
    string t = "add";

    cout << isIsomorphic(s, t);

    return 0;
}