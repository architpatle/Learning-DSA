#include <iostream>
#include <unordered_set>
using namespace std;

int lengthOfLongestSubstring(string str)
{
    unordered_set<char> s;
    int st = 0, en = 0;
    int maxLen = 0;

    while (st < str.size() && en < str.size())
    {
        if (s.find(str[en]) != s.end())
        {
            while (str[st] != str[en])
            {
                s.erase(str[st]);
                st++;
            }
            s.erase(str[st]);
            st++;
            maxLen = max(maxLen, en - st + 1);
        }

        s.insert(str[en]);
        maxLen = max(maxLen, en - st + 1);
        en++;
    }

    return maxLen;
}

int main()
{
    string s = "abcabcbb";
    cout << lengthOfLongestSubstring(s);

    return 0;
}