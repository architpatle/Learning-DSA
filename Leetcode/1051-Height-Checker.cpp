#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int heightChecker(vector<int> &heights)
{
    int n = heights.size();
    vector<int> copy(n, 0);
    int notMatchCount = 0;

    for (int i = 0; i < n; i++)
    {
        copy[i] = heights[i];
    }

    sort(copy.begin(), copy.end());

    for (int i = 0; i < n; i++)
    {
        if (heights[i] != copy[i])
            notMatchCount++;
    }

    return notMatchCount;
}

int main()
{
    vector<int> heights = {1, 1, 4, 2, 1, 3};

    cout << heightChecker(heights);

    return 0;
}