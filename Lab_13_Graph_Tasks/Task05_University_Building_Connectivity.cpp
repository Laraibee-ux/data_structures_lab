// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 5: University Building Connectivity (is the graph connected?)
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<string> names;
    vector<vector<int>> adj;

    void dfs(int u, vector<bool>& visited) const {
        visited[u] = true;
        for (int v : adj[u])
            if (!visited[v]) dfs(v, visited);
    }
public:
    Graph(const vector<string>& b) : n(b.size()), names(b), adj(b.size()) {}

    void addWalkway(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    bool isConnected() const {
        vector<bool> visited(n, false);
        dfs(0, visited);
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                cout << "Cannot reach: " << names[i] << endl;
                return false;
            }
        }
        return true;
    }

    void check() const {
        if (isConnected()) cout << "Result: The graph is CONNECTED.\n";
        else               cout << "Result: The graph is DISCONNECTED.\n";
    }
};

int main() {
    vector<string> b = {"Main Gate", "Library", "CS Block", "Cafeteria", "Admin Block"};

    cout << "--- Case 1: All walkways built ---\n";
    Graph g1(b);
    g1.addWalkway(0, 1);
    g1.addWalkway(1, 2);
    g1.addWalkway(2, 3);
    g1.addWalkway(3, 4);
    g1.check();

    cout << "\n--- Case 2: Admin Block has no walkway ---\n";
    Graph g2(b);
    g2.addWalkway(0, 1);
    g2.addWalkway(1, 2);
    g2.addWalkway(2, 3);
    g2.check();
    return 0;
}
