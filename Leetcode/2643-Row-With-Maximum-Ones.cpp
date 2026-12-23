#include <iostream>
#include <vector>
using namespace std;

vector<int> rowAndMaximumOnes(vector<vector<int>> &mat)
{
    vector<int> ans(2, 0);
    int maxCount = INT32_MIN;

    for (int i = 0; i < mat.size(); i++)
    {
        int count = 0;
        for (int j = 0; j < mat[0].size(); j++)
        {
            if (mat[i][j] == 1)
                count++;
        }

        int prevMax = maxCount;
        maxCount = max(maxCount, prevMax);
        if (prevMax != maxCount)
        {
            ans[0] = i;
            ans[1] = maxCount;
        }
    }

    return ans;
}

int main()
{

    vector<vector<int>> mat = {{0, 1}, {1, 0}};

    vector<int> ans = rowAndMaximumOnes(mat);
    for (int i = 0; i < ans.size(); i++)
    {
        cout << ans[i] << " ";
    }

    return 0;
}