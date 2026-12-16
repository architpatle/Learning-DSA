#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> findFarmland(vector<vector<int>> &land)
{
    vector<vector<int>> ans;

    for (int i = 0; i < land.size(); i++)
    {

        for (int j = 0; j < land.size(); j++)
        {
            vector<int> subAns;

            if (land[i][j] == 1)
            {
                subAns.push_back(i);
                subAns.push_back(j);

                int idxI = i + 1;
                while (idxI < land.size())
                {
                    if (land[idxI][j] == 0)
                        break;
                    idxI++;
                }

                subAns.push_back(--idxI);

                int idxJ = j + 1;
                while (idxJ < land[0].size())
                {
                    if (land[idxI][idxJ] == 0)
                        break;

                    idxJ++;
                }

                subAns.push_back(--idxJ);

                for (int r = i; r <= idxI; r++)
                {
                    for (int c = j; c <= idxJ; c++)
                    {
                        land[r][c] = 0;
                    }
                }
            }
            if (subAns.size() != 0)
                ans.push_back(subAns);
        }
    }

    return ans;
}

int main()
{

    vector<vector<int>> land = {{1, 0, 0}, {0, 1, 1}, {0, 1, 1}};

    vector<vector<int>> ans = findFarmland(land);

    for (int i = 0; i < land.size(); i++)
    {
        for (int j = 0; j < land[0].size(); j++)
        {
            cout << land[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}