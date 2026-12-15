// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 4: City Road Network Using Adjacency List
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numCities;
    vector<string> cities;
    vector<vector<int>> adjList;
public:
    Graph(const vector<string>& names) : numCities(names.size()), cities(names), adjList(names.size()) {}

    void addRoad(int a, int b) {
        adjList[a].push_back(b);
        adjList[b].push_back(a);
    }

    void display() const {
        cout << "City -> Directly connected cities\n";
        for (int i = 0; i < numCities; i++) {
            cout << cities[i] << " -> ";
            for (size_t j = 0; j < adjList[i].size(); j++) {
                cout << cities[adjList[i][j]];
                if (j + 1 < adjList[i].size()) cout << ", ";
            }
            cout << endl;
        }
    }
};

int main() {
    Graph g({"Islamabad", "Lahore", "Karachi", "Peshawar", "Quetta"});
    g.addRoad(0, 1);   // Islamabad - Lahore
    g.addRoad(0, 3);   // Islamabad - Peshawar
    g.addRoad(1, 2);   // Lahore - Karachi
    g.addRoad(2, 4);   // Karachi - Quetta
    g.addRoad(3, 4);   // Peshawar - Quetta
    g.display();
    return 0;
}
