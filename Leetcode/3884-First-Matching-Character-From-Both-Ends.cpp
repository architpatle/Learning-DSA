#include <iostream>
using namespace std;

int firstMatchingIndex(string s)
{
    int start = 0, end = s.size() - 1;

    while (start <= end)
    {
        if (s[start] == s[end])
            return start;

        start++;
        end--;
    }

    return -1;
}

int main()
{
    string s = "abcacbd";

    cout << firstMatchingIndex(s);

    return 0;
}