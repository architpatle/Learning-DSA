#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

string kthDistinct(vector<string> &arr, int k)
{
    unordered_map<string, int> m;
    for (int i = 0; i < arr.size(); i++)
    {
        m[arr[i]]++;
    }

    int idx = 1;
    for (int i = 0; i < arr.size(); i++)
    {
        if (m[arr[i]] == 1)
        {
            if (idx == k)
                return arr[i];
            idx++;
        }
    }

    return "";
}

int main()
{
    vector<string> arr = {"d", "b", "c", "b", "c", "a"};
    int k = 2;

    cout << kthDistinct(arr, k);
    return 0;
}