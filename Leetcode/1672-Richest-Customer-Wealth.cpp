#include <iostream>
#include <vector>
using namespace std;

int maximumWealth(vector<vector<int>> &accounts)
{
    int maxWealth = INT32_MIN;

    for (int i = 0; i < accounts.size(); i++)
    {
        int currWealth = 0;
        for (int j = 0; j < accounts[0].size(); j++)
        {
            currWealth += accounts[i][j];
        }

        maxWealth = max(maxWealth, currWealth);
    }

    return maxWealth;
}

int main()
{
    vector<vector<int>> accounts = {{1, 2, 3}, {3, 2, 1}};

    cout << "Maximum Wealth : " << maximumWealth(accounts);

    return 0;
}