// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 15: Shortest Route Between Campus Buildings using BFS (parent array)
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<vector<int>> adj;
public:
    Graph(int locations) : n(locations), adj(locations) {}

    void addRoad(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void shortestPath(int src, int dest) const {
        vector<bool> visited(n, false);
        vector<int> parent(n, -1);
        queue<int> q;
        visited[src] = true;
        q.push(src);

        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }

        if (!visited[dest]) {
            cout << "No route exists.\n";
            return;
        }

        // Rebuild path from destination back to source
        vector<int> path;
        for (int v = dest; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "Shortest route from location " << src << " to location " << dest << ":\n";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << "\nTotal number of roads: " << path.size() - 1 << endl;
    }
};

int main() {
    Graph g(6);
    g.addRoad(0, 1);
    g.addRoad(0, 2);
    g.addRoad(1, 3);
    g.addRoad(2, 3);
    g.addRoad(3, 4);
    g.addRoad(4, 5);
    g.shortestPath(0, 5);
    return 0;
}
