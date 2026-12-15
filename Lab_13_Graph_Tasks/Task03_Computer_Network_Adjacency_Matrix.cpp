// Lab 13 - Graph | Name: Syed Muhammad Zohaib | Roll No: 2502458
// Task 3: Computer Network Using Adjacency Matrix (4 x 4)
#include <iostream>
#include <string>
using namespace std;

class Graph {
private:
    static const int N = 4;
    int matrix[N][N];
    string labels[N];
public:
    Graph() {
        for (int i = 0; i < N; i++) {
            labels[i] = "PC" + to_string(i + 1);
            for (int j = 0; j < N; j++) matrix[i][j] = 0;
        }
    }

    void addConnection(int a, int b) {
        matrix[a][b] = 1;
        matrix[b][a] = 1;      // undirected network cable
    }

    void display() const {
        cout << "Adjacency Matrix of the Computer Network\n\n     ";
        for (int i = 0; i < N; i++) cout << labels[i] << "  ";
        cout << "\n";
        for (int i = 0; i < N; i++) {
            cout << labels[i] << "   ";
            for (int j = 0; j < N; j++) cout << matrix[i][j] << "    ";
            cout << "\n";
        }
    }
};

int main() {
    Graph g;
    g.addConnection(0, 1);   // PC1 - PC2
    g.addConnection(0, 2);   // PC1 - PC3
    g.addConnection(1, 3);   // PC2 - PC4
    g.addConnection(2, 3);   // PC3 - PC4
    g.display();
    return 0;
}
