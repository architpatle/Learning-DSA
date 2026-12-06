#include <iostream>
#include <vector>
using namespace std;

vector<bool> kidsWithCandies(vector<int> &candies, int extraCandies)
{
    vector<bool> result(candies.size(), false);
    int maxNum = INT16_MIN;

    for (int i = 0; i < candies.size(); i++)
    {
        maxNum = max(maxNum, candies[i]);
    }

    for (int i = 0; i < candies.size(); i++)
    {
        if (candies[i] + extraCandies >= maxNum)
        {
            result[i] = true;
        }
        else
        {
            result[i] = false;
        }
    }

    return result;
}

int main()
{
    vector<int> candies = {2, 3, 5, 1, 3};
    int extraCandies = 3;

    vector<bool> result = kidsWithCandies(candies, extraCandies);
    for (bool val : result)
    {
        cout << val << " ";
    }

    return 0;
}