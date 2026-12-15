// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 12: Hospital Department Navigation using BFS
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<string> depts;
    vector<vector<int>> adj;
public:
    Graph(const vector<string>& names) : n(names.size()), depts(names), adj(names.size()) {}

    void addPathway(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void bfs(int start) const {
        vector<bool> visited(n, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        int order = 1;
        cout << "Visiting order starting from " << depts[start] << ":\n";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << order++ << ". " << depts[u] << endl;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }
};

int main() {
    Graph g({"Reception", "Emergency", "OPD", "Laboratory", "Radiology", "Pharmacy", "Surgery"});
    g.addPathway(0, 1);
    g.addPathway(0, 2);
    g.addPathway(1, 3);
    g.addPathway(2, 4);
    g.addPathway(2, 5);
    g.addPathway(3, 6);
    g.bfs(0);
    return 0;
}
