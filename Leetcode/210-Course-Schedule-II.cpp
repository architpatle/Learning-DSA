#include <iostream>
#include <vector>
#include <stack>
using namespace std;

bool detectCycle(int src, vector<bool> &vis, vector<bool> &recPath, vector<vector<int>> &edges)
{
    vis[src] = true;
    recPath[src] = true;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][1];
        int v = edges[i][0];

        if (src = u)
        {
            if (!vis[v])
            {
                if (detectCycle(v, vis, recPath, edges))
                    return true;
            }
            else if (recPath[v])
            {
                return true;
            }
        }
    }

    recPath[src] = false;
    return false;
}

void topoSort(int src, vector<bool> &vis, stack<int> &st, vector<vector<int>> &edges)
{
    vis[src] = true;

    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][1];
        int v = edges[i][0];

        if (src = u)
        {
            if (!vis[v])
                topoSort(v, vis, st, edges);
        }
    }

    st.push(src);
}

vector<int> findOrder(int n, vector<vector<int>> &edges)
{
    vector<bool> vis(n, false);
    vector<bool> recPath(n, false);
    vector<int> ans;

    // detect cycle
    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
        {
            if (detectCycle(i, vis, recPath, edges))
                return ans;
        }
    }

    // topo sort order
    vis.assign(n, false);
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
            topoSort(i, vis, st, edges);
    }

    while (!st.empty())
    {
        ans.push_back(st.top());
        st.pop();
    }

    return ans;
}

int main()
{
    int numCourses = 2;
    vector<vector<int>> prerequisites = {{1, 0}};
    return 0;
}