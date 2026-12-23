#include <iostream>
#include <unordered_map>
using namespace std;

int minDeletion(string s, int k)
{
    unordered_map<char, int> m;
    int deletions = 0;

    for (char c : s)
    {
        m[c]++;
    }

    while (m.size() > k)
    {
        int minFreq = INT32_MAX;
        char minChar;

        for (auto it : m)
        {
            int currMin = minFreq;
            minFreq = min(minFreq, it.second);

            if (currMin != minFreq)
                minChar = it.first;
        }
        deletions += minFreq;
        m.erase(minChar);
    }

    return deletions;
}

int main()
{
    string s = "abc";
    int k = 2;

    cout << minDeletion(s, k);

    return 0;
}