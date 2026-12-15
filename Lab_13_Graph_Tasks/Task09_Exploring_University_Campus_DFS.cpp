// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 9: Exploring a University Campus using DFS (adjacency list)
#include <iostream>
#include <stack>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<string> buildings;
    vector<vector<int>> adj;
public:
    Graph(const vector<string>& names) : n(names.size()), buildings(names), adj(names.size()) {}

    void addConnection(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Iterative DFS using an explicit stack
    void dfs(int start) const {
        vector<bool> visited(n, false);
        stack<int> st;
        st.push(start);
        cout << "DFS from " << buildings[start] << ":\n";
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (visited[u]) continue;
            visited[u] = true;
            cout << buildings[u] << "  ";
            // push in reverse so the first neighbour is explored first
            for (int i = (int)adj[u].size() - 1; i >= 0; i--)
                if (!visited[adj[u][i]]) st.push(adj[u][i]);
        }
        cout << endl;
    }
};

int main() {
    Graph g({"Main Gate", "Library", "CS Block", "Cafeteria", "Admin Block", "Hostel", "Sports Ground"});
    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 4);
    g.addConnection(3, 5);
    g.addConnection(4, 6);
    g.dfs(0);
    return 0;
}
