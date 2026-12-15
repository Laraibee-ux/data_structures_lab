// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 7: Separate Social Groups (connected components)
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<string> users;
    vector<vector<int>> adj;

    void dfs(int u, vector<bool>& visited, vector<int>& group) const {
        visited[u] = true;
        group.push_back(u);
        for (int v : adj[u])
            if (!visited[v]) dfs(v, visited, group);
    }
public:
    Graph(const vector<string>& names) : n(names.size()), users(names), adj(names.size()) {}

    void addFriendship(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void findGroups() const {
        vector<bool> visited(n, false);
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                vector<int> group;
                dfs(i, visited, group);
                count++;
                cout << "Group " << count << ": ";
                for (int u : group) cout << users[u] << " ";
                cout << endl;
            }
        }
        cout << "Total number of separate friend groups: " << count << endl;
    }
};

int main() {
    Graph g({"Ali", "Sara", "Ahmed", "Fatima", "Usman", "Hina", "Bilal", "Zara"});
    g.addFriendship(0, 1);   // Group 1: Ali, Sara, Ahmed
    g.addFriendship(1, 2);
    g.addFriendship(3, 4);   // Group 2: Fatima, Usman
    g.addFriendship(5, 6);   // Group 3: Hina, Bilal, Zara
    g.addFriendship(6, 7);
    g.findGroups();
    return 0;
}
