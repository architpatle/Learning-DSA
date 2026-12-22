#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> reverseSubmatrix(vector<vector<int>> &grid, int x,
                                     int y, int k)
{
    for (int i = y; i <y+ k; i++)
    {
        int st = x, end = x + k - 1;

        while (st < end)
        {
            swap(grid[st][i], grid[end][i]);
            st++;
            end--;
        }
    }

    return grid;
}

int main()
{
    vector<vector<int>> grid = {{3, 4, 2, 3}, {2, 3, 4, 2}};
    int x = 0;
    int y = 2;
    int k = 2;

    return 0;
}