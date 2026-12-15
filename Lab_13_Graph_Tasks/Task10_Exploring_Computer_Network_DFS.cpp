// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 10: Exploring a Computer Network - recursive DFS with visited array
#include <iostream>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<vector<int>> adj;
    vector<bool> visited;

    void dfsUtil(int u) {
        visited[u] = true;
        cout << "PC" << u + 1 << "  ";
        for (int v : adj[u])
            if (!visited[v]) dfsUtil(v);   // recursion
    }
public:
    Graph(int computers) : n(computers), adj(computers), visited(computers, false) {}

    void addConnection(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void dfs(int start) {
        visited.assign(n, false);
        cout << "DFS traversal order starting from PC" << start + 1 << ":\n";
        dfsUtil(start);
        cout << endl;
    }
};

int main() {
    Graph g(6);
    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 4);
    g.addConnection(3, 5);
    g.addConnection(4, 5);
    g.dfs(0);
    return 0;
}
