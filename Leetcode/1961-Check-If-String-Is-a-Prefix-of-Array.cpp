#include <iostream>
#include <vector>
using namespace std;

bool isPrefixString(string s, vector<string> &words)
{
    int idx = 0;
    for (string word : words)
    {
        int i = 0;

        while (i < word.size() && idx < s.size())
        {
            if (s.size() - idx < word.size() - i)
                return false;

            if (s[idx] != word[i])
                return false;

            i++;
            idx++;
        }
    }

    return idx == s.size() ? true : false;
}

int main()
{
    string s = "iloveleetcode";
    vector<string> words = {"i", "love", "leetcode", "apples"};

    cout << isPrefixString(s, words);

    return 0;
}