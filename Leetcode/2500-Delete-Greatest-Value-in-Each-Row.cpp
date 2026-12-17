#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int deleteGreatestValue(vector<vector<int>> &grid)
{
    for (int i = 0; i < grid.size(); i++)
    {
        sort(grid[i].begin(), grid[i].end());
    }

    int ans = 0;

    for (int i = 0; i < grid.size(); i++)
    {
        int currMax = INT32_MIN;
        for (int j = grid[0].size() - 1; j >= 0; j--)
        {
            currMax = max(currMax, grid[j][i]);
        }

        ans += currMax;
    }

    return ans;
}

int main()
{
    vector<vector<int>> grid = {{1, 2, 4}, {3, 3, 1}};

    cout << deleteGreatestValue(grid);
    return 0;
}