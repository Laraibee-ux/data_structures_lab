// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 1: Social Media Friendship Network (undirected graph)
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numUsers;
    vector<string> users;
    vector<vector<int>> adj;   // adjacency list
public:
    Graph(const vector<string>& names) : numUsers(names.size()), users(names), adj(names.size()) {}

    // Friendship works both ways -> undirected edge
    void addFriendship(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void display() const {
        cout << "Users and their friendships:\n";
        for (int i = 0; i < numUsers; i++) {
            cout << users[i] << " is friends with: ";
            for (int f : adj[i]) cout << users[f] << " ";
            cout << endl;
        }
    }
};

int main() {
    Graph g({"Ali", "Sara", "Ahmed", "Fatima", "Usman"});
    g.addFriendship(0, 1);   // Ali - Sara
    g.addFriendship(0, 2);   // Ali - Ahmed
    g.addFriendship(1, 3);   // Sara - Fatima
    g.addFriendship(2, 3);   // Ahmed - Fatima
    g.addFriendship(3, 4);   // Fatima - Usman
    g.display();
    return 0;
}
