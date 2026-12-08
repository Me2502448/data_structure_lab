/*
 Task 1: University Student Record Management System

 HASH TABLE + SEPARATE CHAINING (in simple words):
   - The hash table has 10 slots (index 0 to 9).
   - The hash function decides the slot:   index = Student ID % 10
   - Two different IDs can give the SAME index. This is called a COLLISION.
       Example: 105 % 10 = 5  and  115 % 10 = 5
   - Separate Chaining solves a collision: every slot holds a LINKED LIST,
     so all records with the same index are joined one after another.

       Index 5:  [105] -> [115] -> NULL
*/

#include <iostream>
#include <string>
using namespace std;

// ------------------------------------------------------------
// Student Node: one record, also one node of a linked list
// ------------------------------------------------------------
class Student {
public:
    int id;
    string name;
    string department;
    Student* next;          // pointer to the next record in the same slot

    Student(int id, string name, string department) {
        this->id = id;
        this->name = name;
        this->department = department;
        next = NULL;      // a new node does not point to anything yet
    }

    // print the full record
    void show() {
        cout << "ID: " << id << ", Name: " << name << ", Department: " << department;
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
    Student* table[SIZE];   // every slot stores the HEAD of a linked list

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
            Student* current = table[i];
            while (current != NULL) {
                Student* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // INSERTION: add a new student at the END of its chain
    void insertRecord(int id, string name, string department) {
        int index = hashFunction(id);

        // do not allow the same ID twice
        Student* check = table[index];
        while (check != NULL) {
            if (check->id == id) {
                cout << "Student ID " << id << " already exists. Not inserted." << endl;
                return;
            }
            check = check->next;
        }

        Student* newNode = new Student(id, name, department);

        if (table[index] == NULL) {
            table[index] = newNode;           // empty slot: new node becomes the head
            cout << "Inserted " << id << " at index " << index << endl;
        } else {
            Student* current = table[index];    // slot is used: go to the last node
            while (current->next != NULL)
                current = current->next;
            current->next = newNode;          // attach the new node at the end
            cout << "Inserted " << id << " at index " << index
                 << "  (COLLISION: added to the chain)" << endl;
        }
    }

    // SEARCHING: find a student using the Student ID
    void searchRecord(int id) {
        int index = hashFunction(id);         // 1) the hash function tells the slot
        Student* current = table[index];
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
        cout << "Student ID " << id << " NOT FOUND." << endl;
    }

    // DELETION: remove a student using the Student ID
    void deleteRecord(int id) {
        int index = hashFunction(id);
        Student* current = table[index];
        Student* previous = NULL;               // the node just before "current"

        // move forward until we find the ID (or reach the end)
        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Cannot delete. Student ID " << id << " NOT FOUND." << endl;
            return;
        }

        if (previous == NULL)
            table[index] = current->next;     // deleting the first node: move the head
        else
            previous->next = current->next;   // skip the node: link previous to next

        delete current;
        cout << "Deleted Student ID " << id << " from index " << index << endl;
    }

    // UPDATING: change the information of a student
    void updateRecord(int id, string name, string department) {
        int index = hashFunction(id);
        Student* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                current->name = name;
                current->department = department;
                cout << "Updated Student ID " << id << " -> ";
                current->show();
                cout << endl;
                return;
            }
            current = current->next;
        }
        cout << "Cannot update. Student ID " << id << " NOT FOUND." << endl;
    }

    // DISPLAY the hash table: every index, its linked list and the count
    void displayTable() {
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";

            int count = 0;
            Student* current = table[i];
            while (current != NULL) {
                current->brief();
                cout << " -> ";
                current = current->next;
                count++;
            }
            cout << "NULL" << "   (Count: " << count << ")" << endl;
            total = total + count;
        }
        cout << "Total students stored: " << total << endl;
    }
};

int main() {
    HashTable table;

    cout << "---- Inserting students ----" << endl;
    table.insertRecord(105, "Ali", "CS");
    table.insertRecord(115, "Sara", "SE");
    table.insertRecord(125, "Bilal", "DS");
    table.insertRecord(135, "Hina", "AI");
    table.insertRecord(106, "Usman", "CS");
    table.insertRecord(116, "Zara", "AI");
    table.insertRecord(126, "Omar", "DS");

    cout << endl << "---- Hash Table (indexes, linked lists and counts) ----" << endl;
    table.displayTable();

    cout << endl << "---- Searching ----" << endl;
    table.searchRecord(125);
    table.searchRecord(999);

    cout << endl << "---- Updating student 116 ----" << endl;
    table.updateRecord(116, "Zara Khan", "SE");

    cout << endl << "---- Deleting student 115 ----" << endl;
    table.deleteRecord(115);
    table.deleteRecord(777);

    cout << endl << "---- Updated Hash Table ----" << endl;
    table.displayTable();

    return 0;
}
