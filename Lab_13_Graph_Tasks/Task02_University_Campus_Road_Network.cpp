// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 2: University Campus Road Network (undirected graph)
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numBuildings;
    vector<string> buildings;
    vector<vector<int>> adj;
public:
    Graph(const vector<string>& names) : numBuildings(names.size()), buildings(names), adj(names.size()) {}

    void addRoad(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void display() const {
        cout << "Campus buildings and connected roads:\n";
        for (int i = 0; i < numBuildings; i++) {
            cout << buildings[i] << " -> ";
            for (int b : adj[i]) cout << buildings[b] << "  ";
            cout << endl;
        }
    }
};

int main() {
    Graph g({"Main Gate", "Library", "CS Department", "Cafeteria", "Admin Block"});
    g.addRoad(0, 1);
    g.addRoad(0, 4);
    g.addRoad(1, 2);
    g.addRoad(1, 3);
    g.addRoad(2, 3);
    g.addRoad(3, 4);
    g.display();
    return 0;
}
