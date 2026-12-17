#include <iostream>
#include <vector>
using namespace std;

int diagonalSum(vector<vector<int>> &mat)
{

    int ans = 0;

    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat[0].size(); j++)
        {
            if (i == j)
                ans += mat[i][j];

            if (i != j && i == mat.size() - 1 - j)
                ans += mat[i][j];
        }
    }

    return ans;
}

int main()
{

    vector<vector<int>> mat = {{1, 2, 3}, {
                                              4,
                                              5,
                                              6,
                                          },
                               {7, 8, 9}};

    return 0;
}