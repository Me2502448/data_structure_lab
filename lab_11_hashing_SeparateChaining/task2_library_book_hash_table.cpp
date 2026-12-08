/*
 Task 2: Library Book Management System

 HASH TABLE + SEPARATE CHAINING (in simple words):
   - The hash table has 10 slots (index 0 to 9).
   - The hash function decides the slot:   index = Book ID % 10
   - Two different IDs can give the SAME index. This is called a COLLISION.
       Example: 201 % 10 = 1  and  211 % 10 = 1
   - Separate Chaining solves a collision: every slot holds a LINKED LIST,
     so all records with the same index are joined one after another.

       Index 1:  [201] -> [211] -> NULL
*/

#include <iostream>
#include <string>
using namespace std;

// ------------------------------------------------------------
// Book Node: one record, also one node of a linked list
// ------------------------------------------------------------
class Book {
public:
    int id;
    string title;
    string author;
    Book* next;          // pointer to the next record in the same slot

    Book(int id, string title, string author) {
        this->id = id;
        this->title = title;
        this->author = author;
        next = NULL;      // a new node does not point to anything yet
    }

    // print the full record
    void show() {
        cout << "ID: " << id << ", Title: " << title << ", Author: " << author;
    }

    // print a short form (used when we draw the table)
    void brief() {
        cout << "[" << id << " | " << title << "]";
    }
};

// ------------------------------------------------------------
// Hash Table class (Separate Chaining)
// ------------------------------------------------------------
class HashTable {
private:
    static const int SIZE = 10;
    Book* table[SIZE];   // every slot stores the HEAD of a linked list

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
            Book* current = table[i];
            while (current != NULL) {
                Book* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // INSERTION: add a new book at the END of its chain
    void insertRecord(int id, string title, string author) {
        int index = hashFunction(id);

        // do not allow the same ID twice
        Book* check = table[index];
        while (check != NULL) {
            if (check->id == id) {
                cout << "Book ID " << id << " already exists. Not inserted." << endl;
                return;
            }
            check = check->next;
        }

        Book* newNode = new Book(id, title, author);

        if (table[index] == NULL) {
            table[index] = newNode;           // empty slot: new node becomes the head
            cout << "Inserted " << id << " at index " << index << endl;
        } else {
            Book* current = table[index];    // slot is used: go to the last node
            while (current->next != NULL)
                current = current->next;
            current->next = newNode;          // attach the new node at the end
            cout << "Inserted " << id << " at index " << index
                 << "  (COLLISION: added to the chain)" << endl;
        }
    }

    // SEARCHING: find a book using the Book ID
    void searchRecord(int id) {
        int index = hashFunction(id);         // 1) the hash function tells the slot
        Book* current = table[index];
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
        cout << "Book ID " << id << " NOT FOUND." << endl;
    }

    // DELETION: remove a book using the Book ID
    void deleteRecord(int id) {
        int index = hashFunction(id);
        Book* current = table[index];
        Book* previous = NULL;               // the node just before "current"

        // move forward until we find the ID (or reach the end)
        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Cannot delete. Book ID " << id << " NOT FOUND." << endl;
            return;
        }

        if (previous == NULL)
            table[index] = current->next;     // deleting the first node: move the head
        else
            previous->next = current->next;   // skip the node: link previous to next

        delete current;
        cout << "Deleted Book ID " << id << " from index " << index << endl;
    }

    // UPDATING: change the information of a book
    void updateRecord(int id, string title, string author) {
        int index = hashFunction(id);
        Book* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                current->title = title;
                current->author = author;
                cout << "Updated Book ID " << id << " -> ";
                current->show();
                cout << endl;
                return;
            }
            current = current->next;
        }
        cout << "Cannot update. Book ID " << id << " NOT FOUND." << endl;
    }

    // DISPLAY the hash table: every index, its linked list and the count
    void displayTable() {
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";

            int count = 0;
            Book* current = table[i];
            while (current != NULL) {
                current->brief();
                cout << " -> ";
                current = current->next;
                count++;
            }
            cout << "NULL" << "   (Count: " << count << ")" << endl;
            total = total + count;
        }
        cout << "Total books stored: " << total << endl;
    }

    // Display only the Book IDs, grouped by their hash index
    void displayBookIDs() {
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Book* current = table[i];
            if (current == NULL)
                cout << "empty";
            while (current != NULL) {
                cout << current->id << " -> ";
                current = current->next;
                if (current == NULL)
                    cout << "NULL";
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable table;

    cout << "---- Inserting books ----" << endl;
    table.insertRecord(201, "C++ Primer", "Stanley Lippman");
    table.insertRecord(211, "Algorithms", "Robert Sedgewick");
    table.insertRecord(221, "Database Systems", "Ramez Elmasri");
    table.insertRecord(202, "Operating Systems", "Andrew Tanenbaum");
    table.insertRecord(212, "Computer Networks", "James Kurose");
    table.insertRecord(222, "Artificial Intelligence", "Stuart Russell");
    table.insertRecord(203, "Discrete Mathematics", "Kenneth Rosen");

    cout << endl << "---- All Book IDs according to their hash index ----" << endl;
    table.displayBookIDs();

    cout << endl << "---- Hash Table after insertions ----" << endl;
    table.displayTable();

    cout << endl << "---- Insertion: add a new book 213 ----" << endl;
    table.insertRecord(213, "Compilers", "Alfred Aho");
    table.displayTable();

    cout << endl << "---- Searching book 212 ----" << endl;
    table.searchRecord(212);
    table.displayTable();

    cout << endl << "---- Updating book 222 (title and author) ----" << endl;
    table.updateRecord(222, "Machine Learning", "Tom Mitchell");
    table.displayTable();

    cout << endl << "---- Deleting book 211 ----" << endl;
    table.deleteRecord(211);
    table.displayTable();

    cout << endl << "---- Book IDs after all operations ----" << endl;
    table.displayBookIDs();

    return 0;
}
