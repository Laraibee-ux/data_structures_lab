// ============================================================
// Lab 10 - Hash Functions
// Task 2: Library Book Management System
// Hash Function  : Book ID % Table Size
// Collision      : Linear Probing
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Book {
public:
    int    bookID;
    string bookTitle;
    string authorName;
    bool   occupied;          // false = empty slot

    Book() {
        bookID = 0;
        bookTitle = "";
        authorName = "";
        occupied = false;
    }

    Book(int id, string a, string b) {
        bookID = id;
        bookTitle = a;
        authorName = b;
        occupied = true;
    }
};

// ---------- Hash Table class ----------
class BookHashTable {
private:
    Book table[TABLE_SIZE];  // array of records
    int count;                // number of records stored

    // Hash Function: Book ID % Table Size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    BookHashTable() {
        count = 0;
    }

    // Insert using Linear Probing
    void insert(int id, string a, string b) {
        if (count == TABLE_SIZE) {
            cout << "Hash Table is full! Cannot insert " << id << endl;
            return;
        }

        int index = hashFunction(id);
        cout << "Inserting Book ID " << id << " -> hash index = "
             << id << " % " << TABLE_SIZE << " = " << index;

        // Linear probing: move to next slot (wrap around) while occupied
        int probes = 0;
        while (table[index].occupied) {
            cout << "\n    Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        table[index] = Book(id, a, b);
        count++;

        cout << "\n    Stored at index " << index;
        if (probes > 0)
            cout << " (after " << probes << " collision(s))";
        cout << endl << endl;
    }

    // Display the final Hash Table
    void display() {
        cout << "================== FINAL HASH TABLE ==================" << endl;
        cout << left << setw(8)  << "Index"
             << setw(18) << "Book ID"
             << setw(20) << "Book Title"
             << setw(20) << "Author Name" << endl;
        cout << "------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(18) << table[i].bookID
                     << setw(20) << table[i].bookTitle
                     << setw(20) << table[i].authorName << endl;
            } else {
                cout << setw(18) << "---"
                     << setw(20) << "(empty)"
                     << setw(20) << "---" << endl;
            }
        }
        cout << "======================================================" << endl;
    }
};

// ---------- Main ----------
int main() {
    BookHashTable ht;

    cout << "*** Library Book Management System ***" << endl;
    cout << "Table Size         = " << TABLE_SIZE << endl;
    cout << "Hash Function      = Book ID % Table Size" << endl;
    cout << "Collision Handling = Linear Probing" << endl << endl;

    ht.insert(301, "Data Structures", "Mark Allen");
    ht.insert(311, "C++ Programming", "Bjarne");
    ht.insert(321, "Database Systems", "Elmasri");
    ht.insert(305, "Computer Networks", "Tanenbaum");
    ht.insert(315, "Operating Systems", "Galvin");
    ht.insert(308, "Artificial Intelligence", "Russell");
    ht.display();
    return 0;
}
