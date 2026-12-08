/*
 Task 3: Employee Record Management System

 HASH TABLE + SEPARATE CHAINING (in simple words):
   - The hash table has 10 slots (index 0 to 9).
   - The hash function decides the slot:   index = Employee ID % 10
   - Two different IDs can give the SAME index. This is called a COLLISION.
       Example: 301 % 10 = 1  and  311 % 10 = 1
   - Separate Chaining solves a collision: every slot holds a LINKED LIST,
     so all records with the same index are joined one after another.

       Index 1:  [301] -> [311] -> NULL
*/

#include <iostream>
#include <string>
using namespace std;

// ------------------------------------------------------------
// Employee Node: one record, also one node of a linked list
// ------------------------------------------------------------
class Employee {
public:
    int id;
    string name;
    int salary;
    Employee* next;          // pointer to the next record in the same slot

    Employee(int id, string name, int salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
        next = NULL;      // a new node does not point to anything yet
    }

    // print the full record
    void show() {
        cout << "ID: " << id << ", Name: " << name << ", Salary: " << salary;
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
    Employee* table[SIZE];   // every slot stores the HEAD of a linked list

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
            Employee* current = table[i];
            while (current != NULL) {
                Employee* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // INSERTION: add a new employee at the END of its chain
    void insertRecord(int id, string name, int salary) {
        int index = hashFunction(id);

        // do not allow the same ID twice
        Employee* check = table[index];
        while (check != NULL) {
            if (check->id == id) {
                cout << "Employee ID " << id << " already exists. Not inserted." << endl;
                return;
            }
            check = check->next;
        }

        Employee* newNode = new Employee(id, name, salary);

        if (table[index] == NULL) {
            table[index] = newNode;           // empty slot: new node becomes the head
            cout << "Inserted " << id << " at index " << index << endl;
        } else {
            Employee* current = table[index];    // slot is used: go to the last node
            while (current->next != NULL)
                current = current->next;
            current->next = newNode;          // attach the new node at the end
            cout << "Inserted " << id << " at index " << index
                 << "  (COLLISION: added to the chain)" << endl;
        }
    }

    // SEARCHING: find a employee using the Employee ID
    void searchRecord(int id) {
        int index = hashFunction(id);         // 1) the hash function tells the slot
        Employee* current = table[index];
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
        cout << "Employee ID " << id << " NOT FOUND." << endl;
    }

    // DELETION: remove a employee using the Employee ID
    void deleteRecord(int id) {
        int index = hashFunction(id);
        Employee* current = table[index];
        Employee* previous = NULL;               // the node just before "current"

        // move forward until we find the ID (or reach the end)
        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Cannot delete. Employee ID " << id << " NOT FOUND." << endl;
            return;
        }

        if (previous == NULL)
            table[index] = current->next;     // deleting the first node: move the head
        else
            previous->next = current->next;   // skip the node: link previous to next

        delete current;
        cout << "Deleted Employee ID " << id << " from index " << index << endl;
    }

    // UPDATING: change the information of a employee
    void updateRecord(int id, string name, int salary) {
        int index = hashFunction(id);
        Employee* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                current->name = name;
                current->salary = salary;
                cout << "Updated Employee ID " << id << " -> ";
                current->show();
                cout << endl;
                return;
            }
            current = current->next;
        }
        cout << "Cannot update. Employee ID " << id << " NOT FOUND." << endl;
    }

    // DISPLAY the hash table: every index, its linked list and the count
    void displayTable() {
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";

            int count = 0;
            Employee* current = table[i];
            while (current != NULL) {
                current->brief();
                cout << " -> ";
                current = current->next;
                count++;
            }
            cout << "NULL" << "   (Count: " << count << ")" << endl;
            total = total + count;
        }
        cout << "Total employees stored: " << total << endl;
    }

    // Display all employee records (full details), index by index
    void displayAllRecords() {
        for (int i = 0; i < SIZE; i++) {
            Employee* current = table[i];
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

    cout << "---- Inserting employees ----" << endl;
    table.insertRecord(301, "Ahmed", 50000);
    table.insertRecord(311, "Fatima", 60000);
    table.insertRecord(321, "Hassan", 55000);
    table.insertRecord(302, "Ayesha", 70000);
    table.insertRecord(312, "Imran", 65000);
    table.insertRecord(322, "Noor", 58000);

    cout << endl << "---- All employee records ----" << endl;
    table.displayAllRecords();

    cout << endl << "---- Hash Table after insertions ----" << endl;
    table.displayTable();

    cout << endl << "---- Insertion: add a new employee 303 ----" << endl;
    table.insertRecord(303, "Kamran", 62000);
    table.displayTable();

    cout << endl << "---- Searching employee 311 ----" << endl;
    table.searchRecord(311);
    table.displayTable();

    cout << endl << "---- Updating employee 311 (name and salary) ----" << endl;
    table.updateRecord(311, "Fatima Khan", 75000);
    table.displayTable();

    cout << endl << "---- Deleting employee 321 ----" << endl;
    table.deleteRecord(321);
    table.searchRecord(321);
    table.displayTable();

    cout << endl << "---- All employee records after all operations ----" << endl;
    table.displayAllRecords();

    return 0;
}
