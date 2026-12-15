// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 8: City Transportation Networks (connected components)
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<string> cities;
    vector<vector<int>> adj;

    void dfs(int u, vector<bool>& visited, vector<int>& comp) const {
        visited[u] = true;
        comp.push_back(u);
        for (int v : adj[u])
            if (!visited[v]) dfs(v, visited, comp);
    }
public:
    Graph(const vector<string>& names) : n(names.size()), cities(names), adj(names.size()) {}

    void addRoad(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void findNetworks() const {
        vector<bool> visited(n, false);
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                vector<int> comp;
                dfs(i, visited, comp);
                count++;
                cout << "Network " << count << ": ";
                for (int c : comp) cout << cities[c] << "  ";
                cout << endl;
            }
        }
        cout << "Total number of separate transportation networks: " << count << endl;
    }
};

int main() {
    Graph g({"Islamabad", "Rawalpindi", "Lahore", "Peshawar", "Karachi", "Hyderabad", "Quetta"});
    g.addRoad(0, 1);
    g.addRoad(1, 2);
    g.addRoad(0, 3);
    g.addRoad(4, 5);
    // Quetta (6) has no road connection
    g.findNetworks();
    return 0;
}
