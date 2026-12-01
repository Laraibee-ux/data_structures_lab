// ============================================================
// Lab 10 - Hash Functions
// Task 3: University Course Registration System
// Hash Function  : Registration ID % Table Size
// Collision      : Linear Probing
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Registration {
public:
    int    registrationID;
    string studentName;
    string courseCode;
    bool   occupied;          // false = empty slot

    Registration() {
        registrationID = 0;
        studentName = "";
        courseCode = "";
        occupied = false;
    }

    Registration(int id, string a, string b) {
        registrationID = id;
        studentName = a;
        courseCode = b;
        occupied = true;
    }
};

// ---------- Hash Table class ----------
class RegistrationHashTable {
private:
    Registration table[TABLE_SIZE];  // array of records
    int count;                // number of records stored

    // Hash Function: Registration ID % Table Size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    RegistrationHashTable() {
        count = 0;
    }

    // Insert using Linear Probing
    void insert(int id, string a, string b) {
        if (count == TABLE_SIZE) {
            cout << "Hash Table is full! Cannot insert " << id << endl;
            return;
        }

        int index = hashFunction(id);
        cout << "Inserting Registration ID " << id << " -> hash index = "
             << id << " % " << TABLE_SIZE << " = " << index;

        // Linear probing: move to next slot (wrap around) while occupied
        int probes = 0;
        while (table[index].occupied) {
            cout << "\n    Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        table[index] = Registration(id, a, b);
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
             << setw(18) << "Registration ID"
             << setw(20) << "Student Name"
             << setw(20) << "Course Code" << endl;
        cout << "------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(18) << table[i].registrationID
                     << setw(20) << table[i].studentName
                     << setw(20) << table[i].courseCode << endl;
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
    RegistrationHashTable ht;

    cout << "*** University Course Registration System ***" << endl;
    cout << "Table Size         = " << TABLE_SIZE << endl;
    cout << "Hash Function      = Registration ID % Table Size" << endl;
    cout << "Collision Handling = Linear Probing" << endl << endl;

    ht.insert(401, "Usman", "CS101");
    ht.insert(411, "Fatima", "AI201");
    ht.insert(421, "Hamza", "SE301");
    ht.insert(406, "Zain", "CS102");
    ht.insert(416, "Maryam", "AI202");
    ht.insert(426, "Hassan", "SE302");
    ht.insert(408, "Ayesha", "CS103");
    ht.display();
    return 0;
}
