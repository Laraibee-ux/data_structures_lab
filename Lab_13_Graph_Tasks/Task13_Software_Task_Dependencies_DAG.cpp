// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 13: Software Development Task Dependencies using a DAG
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<vector<int>> adj;   // directed adjacency list
public:
    Graph(int tasks) : n(tasks), adj(tasks) {}

    void addDependency(int from, int to) {
        adj[from].push_back(to);   // directed edge only
    }

    void display() const {
        cout << "Tasks and their outgoing dependencies:\n";
        for (int i = 0; i < n; i++) {
            cout << "Task " << i << " -> ";
            if (adj[i].empty()) cout << "(none)";
            for (int v : adj[i]) cout << "Task " << v << "  ";
            cout << endl;
        }
    }

    // A directed graph is a DAG if it has no cycle.
    // Kahn's algorithm: if every vertex can be removed, there is no cycle.
    bool isDAG() const {
        vector<int> indegree(n, 0);
        for (int u = 0; u < n; u++)
            for (int v : adj[u]) indegree[v]++;
        queue<int> q;
        for (int i = 0; i < n; i++) if (indegree[i] == 0) q.push(i);
        int processed = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            processed++;
            for (int v : adj[u]) if (--indegree[v] == 0) q.push(v);
        }
        return processed == n;
    }
};

int main() {
    Graph g(6);
    g.addDependency(0, 1);
    g.addDependency(0, 2);
    g.addDependency(1, 3);
    g.addDependency(2, 3);
    g.addDependency(3, 4);
    g.addDependency(3, 5);
    g.display();
    cout << endl;
    if (g.isDAG()) cout << "Verification: No cycle found - the graph is a valid DAG.\n";
    else           cout << "Verification: Cycle found - NOT a DAG.\n";
    return 0;
}
