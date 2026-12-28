#include <iostream>
#include <list>
#include <stack>
#include <vector>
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
    }

    void dfs(int curr, vector<bool> &vis, stack<int> &st)
    {
        vis[curr] = true;

        for (int v : l[curr])
        {
            if (!vis[v])
            {
                dfs(v, vis, st);
            }
        }

        st.push(curr);
    }

    void topoSort()
    {
        vector<bool> vis(V, false);
        stack<int> st;

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                dfs(i, vis, st);
            }
        }

        while (!st.empty())
        {
            cout << st.top() << " ";
            st.pop();
        }

        cout << endl;
    }
};

int main()
{
    Graph g(6);

    g.addEdge(3, 1);
    g.addEdge(2, 3);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(5, 0);
    g.addEdge(5, 3);

    g.topoSort();

    return 0;
}