// ============================================================
// Lab 10 - Hash Functions
// Task 4: Online Shopping Order Management System
// Hash Function  : Order ID % Table Size
// Collision      : Linear Probing
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Order {
public:
    int    orderID;
    string customerName;
    string productName;
    bool   occupied;          // false = empty slot

    Order() {
        orderID = 0;
        customerName = "";
        productName = "";
        occupied = false;
    }

    Order(int id, string a, string b) {
        orderID = id;
        customerName = a;
        productName = b;
        occupied = true;
    }
};

// ---------- Hash Table class ----------
class OrderHashTable {
private:
    Order table[TABLE_SIZE];  // array of records
    int count;                // number of records stored

    // Hash Function: Order ID % Table Size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    OrderHashTable() {
        count = 0;
    }

    // Insert using Linear Probing
    void insert(int id, string a, string b) {
        if (count == TABLE_SIZE) {
            cout << "Hash Table is full! Cannot insert " << id << endl;
            return;
        }

        int index = hashFunction(id);
        cout << "Inserting Order ID " << id << " -> hash index = "
             << id << " % " << TABLE_SIZE << " = " << index;

        // Linear probing: move to next slot (wrap around) while occupied
        int probes = 0;
        while (table[index].occupied) {
            cout << "\n    Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        table[index] = Order(id, a, b);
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
             << setw(18) << "Order ID"
             << setw(20) << "Customer Name"
             << setw(20) << "Product Name" << endl;
        cout << "------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(18) << table[i].orderID
                     << setw(20) << table[i].customerName
                     << setw(20) << table[i].productName << endl;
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
    OrderHashTable ht;

    cout << "*** Online Shopping Order Management System ***" << endl;
    cout << "Table Size         = " << TABLE_SIZE << endl;
    cout << "Hash Function      = Order ID % Table Size" << endl;
    cout << "Collision Handling = Linear Probing" << endl << endl;

    ht.insert(501, "Ali", "Laptop");
    ht.insert(511, "Ahmed", "Mobile");
    ht.insert(521, "Sara", "Headphones");
    ht.insert(506, "Bilal", "Keyboard");
    ht.insert(516, "Ayesha", "Mouse");
    ht.insert(526, "Hassan", "Monitor");
    ht.insert(508, "Fatima", "Printer");
    ht.insert(518, "Usman", "Tablet");
    ht.display();
    return 0;
}
