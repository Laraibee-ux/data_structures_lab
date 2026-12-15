// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 16: City Transportation Distance using Dijkstra's Algorithm
#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<vector<pair<int,int>>> adj;   // (neighbour, distance)
public:
    Graph(int cities) : n(cities), adj(cities) {}

    void addRoad(int a, int b, int km) {
        adj[a].push_back({b, km});
        adj[b].push_back({a, km});
    }

    void dijkstra(int src, int dest) const {
        vector<int> dist(n, INT_MAX), parent(n, -1);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            if (d > dist[u]) continue;
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first, w = adj[u][i].second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        vector<int> path;
        for (int v = dest; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "Shortest route from City " << char('A' + src) << " to City " << char('A' + dest) << ":\n";
        for (size_t i = 0; i < path.size(); i++) {
            cout << char('A' + path[i]);
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << "\nTotal distance: " << dist[dest] << " km\n";
    }
};

int main() {
    Graph g(5);                 // A=0, B=1, C=2, D=3, E=4
    g.addRoad(0, 1, 4);         // A-B
    g.addRoad(0, 2, 2);         // A-C
    g.addRoad(1, 2, 1);         // B-C
    g.addRoad(1, 3, 5);         // B-D
    g.addRoad(2, 3, 8);         // C-D
    g.addRoad(2, 4, 10);        // C-E
    g.addRoad(3, 4, 2);         // D-E
    g.dijkstra(0, 4);
    return 0;
}
