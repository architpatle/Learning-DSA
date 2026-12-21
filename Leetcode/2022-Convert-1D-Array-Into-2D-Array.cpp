#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> construct2DArray(vector<int> &original, int m, int n)
{
    vector<vector<int>> ans;

    if (original.size() != m * n)
        return ans;

    int idx = 0;
    for (int i = 0; i <= m; i++)
    {
        vector<int> subAns;
        for (int j = 0; j <= n; j++)
        {
            subAns.push_back(original[idx]);
            idx++;
        }

        ans.push_back(subAns);
    }

    return ans;
}

int main()
{
    vector<int> original = {1, 2, 3, 4};
    int m = 2;
    int n = 2;

    vector<vector<int>> ans = construct2DArray(original, m, n);

    for (int i = 0; i < ans.size(); i++)
    {
        for (int j = 0; j < ans[0].size(); j++)
        {
            cout << ans[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}