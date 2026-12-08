/*
 Task 4: Hospital Patient Record Management System

 HASH TABLE + SEPARATE CHAINING (in simple words):
   - The hash table has 10 slots (index 0 to 9).
   - The hash function decides the slot:   index = Patient ID % 10
   - Two different IDs can give the SAME index. This is called a COLLISION.
       Example: 401 % 10 = 1  and  411 % 10 = 1
   - Separate Chaining solves a collision: every slot holds a LINKED LIST,
     so all records with the same index are joined one after another.

       Index 1:  [401] -> [411] -> NULL
*/

#include <iostream>
#include <string>
using namespace std;

// ------------------------------------------------------------
// Patient Node: one record, also one node of a linked list
// ------------------------------------------------------------
class Patient {
public:
    int id;
    string name;
    int age;
    string doctor;
    Patient* next;          // pointer to the next record in the same slot

    Patient(int id, string name, int age, string doctor) {
        this->id = id;
        this->name = name;
        this->age = age;
        this->doctor = doctor;
        next = NULL;      // a new node does not point to anything yet
    }

    // print the full record
    void show() {
        cout << "ID: " << id << ", Name: " << name << ", Age: " << age << ", Doctor: " << doctor;
    }

    // print a short form (used when we draw the table)
    void brief() {
        cout << "[" << id << " | " << name << "]";
    }
};

// ------------------------------------------------------------
// Hash Table class (Separate Chaining)
// ------------------------------------------------------------
class HashTable {
private:
    static const int SIZE = 10;
    Patient* table[SIZE];   // every slot stores the HEAD of a linked list

    // HASH FUNCTION: remainder of the ID divided by 10
    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;      // all slots are empty at the start
    }

    ~HashTable() {
        // free the memory of every node
        for (int i = 0; i < SIZE; i++) {
            Patient* current = table[i];
            while (current != NULL) {
                Patient* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // INSERTION: add a new patient at the END of its chain
    void insertRecord(int id, string name, int age, string doctor) {
        int index = hashFunction(id);

        // do not allow the same ID twice
        Patient* check = table[index];
        while (check != NULL) {
            if (check->id == id) {
                cout << "Patient ID " << id << " already exists. Not inserted." << endl;
                return;
            }
            check = check->next;
        }

        Patient* newNode = new Patient(id, name, age, doctor);

        if (table[index] == NULL) {
            table[index] = newNode;           // empty slot: new node becomes the head
            cout << "Inserted " << id << " at index " << index << endl;
        } else {
            Patient* current = table[index];    // slot is used: go to the last node
            while (current->next != NULL)
                current = current->next;
            current->next = newNode;          // attach the new node at the end
            cout << "Inserted " << id << " at index " << index
                 << "  (COLLISION: added to the chain)" << endl;
        }
    }

    // SEARCHING: find a patient using the Patient ID
    void searchRecord(int id) {
        int index = hashFunction(id);         // 1) the hash function tells the slot
        Patient* current = table[index];
        int position = 1;

        while (current != NULL) {            // 2) look only inside that chain
            if (current->id == id) {
                cout << "FOUND at index " << index << ", position " << position << " -> ";
                current->show();
                cout << endl;
                return;
            }
            current = current->next;
            position++;
        }
        cout << "Patient ID " << id << " NOT FOUND." << endl;
    }

    // DELETION: remove a patient using the Patient ID
    void deleteRecord(int id) {
        int index = hashFunction(id);
        Patient* current = table[index];
        Patient* previous = NULL;               // the node just before "current"

        // move forward until we find the ID (or reach the end)
        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Cannot delete. Patient ID " << id << " NOT FOUND." << endl;
            return;
        }

        if (previous == NULL)
            table[index] = current->next;     // deleting the first node: move the head
        else
            previous->next = current->next;   // skip the node: link previous to next

        delete current;
        cout << "Deleted Patient ID " << id << " from index " << index << endl;
    }

    // UPDATING: change the information of a patient
    void updateRecord(int id, string name, int age, string doctor) {
        int index = hashFunction(id);
        Patient* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                current->name = name;
                current->age = age;
                current->doctor = doctor;
                cout << "Updated Patient ID " << id << " -> ";
                current->show();
                cout << endl;
                return;
            }
            current = current->next;
        }
        cout << "Cannot update. Patient ID " << id << " NOT FOUND." << endl;
    }

    // DISPLAY the hash table: every index, its linked list and the count
    void displayTable() {
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";

            int count = 0;
            Patient* current = table[i];
            while (current != NULL) {
                current->brief();
                cout << " -> ";
                current = current->next;
                count++;
            }
            cout << "NULL" << "   (Count: " << count << ")" << endl;
            total = total + count;
        }
        cout << "Total patients stored: " << total << endl;
    }

    // Display all patient records (full details), index by index
    void displayAllRecords() {
        for (int i = 0; i < SIZE; i++) {
            Patient* current = table[i];
            while (current != NULL) {
                cout << "Index " << i << " | ";
                current->show();
                cout << endl;
                current = current->next;
            }
        }
    }
};

int main() {
    HashTable table;

    cout << "---- Inserting patients ----" << endl;
    table.insertRecord(401, "Ahmed", 30, "Dr. Khan");
    table.insertRecord(411, "Fatima", 45, "Dr. Ali");
    table.insertRecord(421, "Hassan", 28, "Dr. Sana");
    table.insertRecord(402, "Ayesha", 52, "Dr. Khan");
    table.insertRecord(412, "Imran", 60, "Dr. Ali");
    table.insertRecord(422, "Noor", 35, "Dr. Sana");
    table.insertRecord(403, "Kamran", 41, "Dr. Raza");

    cout << endl << "---- All patient records ----" << endl;
    table.displayAllRecords();

    cout << endl << "---- Hash Table after insertions ----" << endl;
    table.displayTable();

    cout << endl << "---- Insertion: add a new patient 413 ----" << endl;
    table.insertRecord(413, "Zainab", 25, "Dr. Raza");
    table.displayTable();

    cout << endl << "---- Searching patient 412 ----" << endl;
    table.searchRecord(412);
    table.displayTable();

    cout << endl << "---- Updating patient 412 (age and doctor) ----" << endl;
    table.updateRecord(412, "Imran", 61, "Dr. Sana");
    table.displayTable();

    cout << endl << "---- Deleting patient 421 ----" << endl;
    table.deleteRecord(421);
    table.searchRecord(421);
    table.displayTable();

    cout << endl << "---- All patient records after all operations ----" << endl;
    table.displayAllRecords();

    return 0;
}
