#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> matrixReshape(vector<vector<int>> &mat, int r, int c)
{
    if (r * c != mat.size() * mat[0].size())
        return mat;

    vector<int> tempArr;

    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat[0].size(); j++)
        {
            tempArr.push_back(mat[i][j]);
        }
    }

    vector<vector<int>> ans;
    int idx = 0;
    for (int i = 0; i < r; i++)
    {
        vector<int> subAns;
        for (int j = 0; j < c; j++)
        {
            subAns.push_back(tempArr[idx]);
            idx++;
        }
        ans.push_back(subAns);
    }

    return ans;
}

int main()
{
    vector<vector<int>> mat = {{1, 2}, {3, 4}};
    int r = 1;
    int c = 4;

    vector<vector<int>> ansMat = matrixReshape(mat, r, c);
    for (int i = 0; i < ansMat.size(); i++)
    {
        for (int j = 0; j < ansMat[0].size(); j++)
        {
            cout << ansMat[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}