#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

bool uniqueOccurrences(vector<int> &arr)
{
    unordered_map<int, int> m;
    unordered_set<int> s;

    for (int i = 0; i < arr.size(); i++)
    {
        m[arr[i]]++;
    }

    for (auto it : m)
    {
        if (s.find(it.second) != s.end())
            return false;

        s.insert(it.second);
    }

    return true;
}

int main()
{

    vector<int> arr = {1, 2, 2, 1, 1, 3};

    cout << uniqueOccurrences(arr);
    return 0;
}