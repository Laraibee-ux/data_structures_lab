// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 11: Finding Friends at Different Levels using BFS
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int n;
    vector<string> users;
    vector<vector<int>> adj;
public:
    Graph(const vector<string>& names) : n(names.size()), users(names), adj(names.size()) {}

    void addFriendship(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void bfs(int start) const {
        vector<bool> visited(n, false);
        vector<int> level(n, -1);
        queue<int> q;
        visited[start] = true;
        level[start] = 0;
        q.push(start);

        int currentLevel = -1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (level[u] != currentLevel) {
                currentLevel = level[u];
                cout << (currentLevel == 0 ? "\nLevel 0 (Start user): " :
                         "\nLevel " + to_string(currentLevel) + (currentLevel == 1 ? " (Direct friends): " : currentLevel == 2 ? " (Friends of friends): " : " (Further connections): "));
            }
            cout << users[u] << "  ";
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    level[v] = level[u] + 1;
                    q.push(v);
                }
            }
        }
        cout << endl;
    }
};

int main() {
    Graph g({"Ali", "Sara", "Ahmed", "Fatima", "Usman", "Hina", "Bilal"});
    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 3);
    g.addFriendship(1, 4);
    g.addFriendship(2, 5);
    g.addFriendship(4, 6);
    cout << "BFS (level by level) starting from Ali:";
    g.bfs(0);
    return 0;
}
