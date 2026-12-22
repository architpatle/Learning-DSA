#include <iostream>
#include <vector>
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

    bool DFSCycleDetect(int src, vector<bool> &vis, int par)
    {
        vis[src] = true;
        list<int> neigh = l[src];

        for (int v = src; v < neigh.size(); v++)
        {
            if (vis[v] == false)
            {
                if (DFSCycleDetect(v, vis, src))
                    return true;
            }
            else if (v != par)
            {
                return true;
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
                if (DFSCycleDetect(i, vis, -1))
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