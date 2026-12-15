// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 6: Internet Network Connectivity (BFS reachability between routers)
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<vector<int>> adj;
public:
    Graph(int routers) : n(routers), adj(routers) {}

    void addLink(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void checkReachability() const {
        vector<bool> visited(n, false);
        queue<int> q;
        q.push(0);
        visited[0] = true;
        int count = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (!visited[v]) { visited[v] = true; count++; q.push(v); }
            }
        }
        cout << "Routers reachable from R1: " << count << " of " << n << endl;
        for (int i = 0; i < n; i++)
            if (!visited[i]) cout << "  R" << i + 1 << " is NOT reachable\n";
        if (count == n) cout << "Result: All routers can communicate with each other.\n";
        else            cout << "Result: Some routers cannot communicate.\n";
    }
};

int main() {
    cout << "--- Case 1: All links working ---\n";
    Graph g1(6);
    g1.addLink(0, 1); g1.addLink(1, 2); g1.addLink(2, 3);
    g1.addLink(3, 4); g1.addLink(4, 5); g1.addLink(0, 5);
    g1.checkReachability();

    cout << "\n--- Case 2: Router R6 has no link ---\n";
    Graph g2(6);
    g2.addLink(0, 1); g2.addLink(1, 2); g2.addLink(2, 3); g2.addLink(3, 4);
    g2.checkReachability();
    return 0;
}
