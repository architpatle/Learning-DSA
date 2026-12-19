#include <iostream>
using namespace std;

string reverseOnlyLetters(string s)
{
    int st = 0, end = s.size() - 1;

    while (st < end)
    {
        if (s[st] < 65 || (s[st] > 90 && s[st] < 97) || s[st] > 122)
        {
            st++;
            continue;
        }

        if (s[end] < 65 || (s[end] > 90 && s[end] < 97) || s[end] > 122)
        {
            end--;
            continue;
        }

        swap(s[st], s[end]);
        st++;
        end--;
    }

    return s;
}

int main()
{

    string s = "a-bC-dEf-ghIj";

    cout << reverseOnlyLetters(s);

    return 0;
}