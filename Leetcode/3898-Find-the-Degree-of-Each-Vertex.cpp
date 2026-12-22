#include <iostream>
#include <vector>
using namespace std;

vector<int> findDegrees(vector<vector<int>> &matrix)
{
    vector<int> ans;

    for (int i = 0; i < matrix.size(); i++)
    {
        int deg = 0;
        for (int j = 0; j < matrix.size(); j++)
        {
            if (matrix[i][j] == 1)
                deg++;
        }
        ans.push_back(deg);
    }

    return ans;
}

int main()
{
    vector<vector<int>> matrix = {{0, 1, 1}, {1, 0, 1}, {1, 1, 0}};

    vector<int> degrees = findDegrees(matrix);
    for (int val : degrees)
    {
        cout << val << " ";
    }

    return 0;
}