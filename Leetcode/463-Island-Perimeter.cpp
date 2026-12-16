#include <iostream>
#include <vector>
using namespace std;

int islandPerimeter(vector<vector<int>> &grid)
{
    int ans = 0;

    for (int i = 0; i < grid.size(); i++)
    {
        for (int j = 0; j < grid.size(); j++)
        {
            int currAns = 0;
            if (grid[i][j] == 1)
            {
                if (i == 0)
                {
                    currAns++;
                }
                else
                {
                    if (grid[i - 1][j] == 0)
                        currAns++;
                }

                if (j == 0)
                {
                    currAns++;
                }
                else
                {
                    if (grid[i][j - 1] == 0)
                        currAns++;
                }

                if (i == grid.size() - 1)
                {
                    currAns++;
                }
                else
                {
                    if (grid[i + 1][j] == 0)
                        currAns++;
                }

                if (j == grid[0].size() - 1)
                {
                    currAns++;
                }
                else
                {
                    if (grid[i][j + 1] == 0)
                        currAns++;
                }
            }
            ans += currAns;
        }
    }
    return ans;
}

int main()
{
    vector<vector<int>> grid = {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}};

    cout << "Perimeter: " << islandPerimeter(grid);
    return 0;
}