#include <iostream>
#include <vector>
using namespace std;

bool detectCycleDFS(int src, vector<bool> &vis, vector<bool> &recPath, vector<vector<int>> &edges)
{
    vis[src] = true;
    recPath[src] = true;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][1];
        int v = edges[i][0];

        if (src == u)
        {
            if (!vis[v])
            {
                if (detectCycleDFS(v, vis, recPath, edges))
                    return true;
            }
            else if (recPath[v])
            {
                return true;
            }
        }

        recPath[src] = false;
        return false;
    }
}

bool canFinish(int n, vector<vector<int>> &edges)
{
    vector<bool> vis(n, false);
    vector<bool> recPath(n, false);

    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
        {
            if (detectCycleDFS(i, vis, recPath, edges))
                return false;
        }
    }

    return true;
}

int main()
{
    int numCourses = 2;
    vector<vector<int>> prerequisites = {{1, 0}};

    cout << canFinish(numCourses, prerequisites);
    return 0;
}