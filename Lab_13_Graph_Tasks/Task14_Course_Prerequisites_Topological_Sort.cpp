// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 14: Course Prerequisites using Topological Sort (Kahn's Algorithm)
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<vector<int>> adj;
public:
    Graph(int courses) : n(courses), adj(courses) {}

    void addPrerequisite(int pre, int course) {
        adj[pre].push_back(course);
    }

    void topologicalSort() const {
        vector<int> indegree(n, 0);
        for (int u = 0; u < n; u++)
            for (int v : adj[u]) indegree[v]++;

        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indegree[i] == 0) q.push(i);

        vector<int> order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indegree[v] == 0) q.push(v);
        }

        if ((int)order.size() != n) {
            cout << "Cycle detected! No valid course order exists.\n";
            return;
        }
        cout << "Valid course completion order:\n";
        for (size_t i = 0; i < order.size(); i++) {
            cout << "Course " << order[i];
            if (i + 1 < order.size()) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    Graph g(6);
    g.addPrerequisite(0, 2);
    g.addPrerequisite(1, 2);
    g.addPrerequisite(2, 3);
    g.addPrerequisite(2, 4);
    g.addPrerequisite(3, 5);
    g.topologicalSort();
    return 0;
}
