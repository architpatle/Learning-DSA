#include <iostream>
#include <vector>
#include <queue>
#include <list>
using namespace std;

class Graph
{
    int V;
    list<int> *l;

public:
    Graph(int V)
    {
        this->V = V;
        l = new list<int>[V];
    }

    void addEdge(int u, int v)
    {
        l[u].push_back(v);
        l[v].push_back(u);
    }

    bool BFSCycleDetect(int src, vector<bool> &vis)
    {
        queue<pair<int, int>> q;
        q.push({src, -1});
        vis[src] = true;

        while (!q.empty())
        {
            int u = q.front().first;
            int parU = q.front().second;
            q.pop();

            list<int> neigh = l[u];

            for (int v : neigh)
            {
                if (vis[v] == false)
                {
                    q.push({v, u});
                    vis[v] = true;
                }
                else if (v != parU)
                {
                    return true;
                }
            }
        }
        return false;
    }

    bool detectCycle()
    {
        vector<bool> vis(V, false);

        for (int i = 0; i < V; i++)
        {
            if (vis[i] == false)
                if (BFSCycleDetect(i, vis))
                    return true;
        }

        return false;
    }
};

int main()
{
    Graph g(5);

    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 1);
    g.addEdge(4, 5);
    g.addEdge(2, 5);

    cout << g.detectCycle();

    return 0;
}