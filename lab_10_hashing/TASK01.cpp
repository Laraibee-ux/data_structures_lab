// ============================================================
// Lab 10 - Hash Functions
// Task 1: Hospital Patient Registration System
// Hash Function  : Patient ID % Table Size
// Collision      : Linear Probing
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Patient {
public:
    int    patientID;
    string patientName;
    string disease;
    bool   occupied;          // false = empty slot

    Patient() {
        patientID = 0;
        patientName = "";
        disease = "";
        occupied = false;
    }

    Patient(int id, string a, string b) {
        patientID = id;
        patientName = a;
        disease = b;
        occupied = true;
    }
};

// ---------- Hash Table class ----------
class PatientHashTable {
private:
    Patient table[TABLE_SIZE];  // array of records
    int count;                // number of records stored

    // Hash Function: Patient ID % Table Size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    PatientHashTable() {
        count = 0;
    }

    // Insert using Linear Probing
    void insert(int id, string a, string b) {
        if (count == TABLE_SIZE) {
            cout << "Hash Table is full! Cannot insert " << id << endl;
            return;
        }

        int index = hashFunction(id);
        cout << "Inserting Patient ID " << id << " -> hash index = "
             << id << " % " << TABLE_SIZE << " = " << index;

        // Linear probing: move to next slot (wrap around) while occupied
        int probes = 0;
        while (table[index].occupied) {
            cout << "\n    Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        table[index] = Patient(id, a, b);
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
             << setw(18) << "Patient ID"
             << setw(20) << "Patient Name"
             << setw(20) << "Disease" << endl;
        cout << "------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(18) << table[i].patientID
                     << setw(20) << table[i].patientName
                     << setw(20) << table[i].disease << endl;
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
    PatientHashTable ht;

    cout << "*** Hospital Patient Registration System ***" << endl;
    cout << "Table Size         = " << TABLE_SIZE << endl;
    cout << "Hash Function      = Patient ID % Table Size" << endl;
    cout << "Collision Handling = Linear Probing" << endl << endl;

    ht.insert(201, "Ahmed", "Fever");
    ht.insert(211, "Sara", "Flu");
    ht.insert(221, "Ali", "Diabetes");
    ht.insert(205, "Hassan", "Allergy");
    ht.insert(215, "Ayesha", "Asthma");
    ht.insert(208, "Bilal", "Fever");
    ht.display();
    return 0;
}
