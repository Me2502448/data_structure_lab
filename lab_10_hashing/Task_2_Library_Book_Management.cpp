#include <iostream>
#include <string>
using namespace std;

class HashTable {
private:
    static const int SIZE = 10;
    int bookID[SIZE];
    string bookTitle[SIZE];
    string authorName[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            bookID[i] = -1;
            bookTitle[i] = "";
            authorName[i] = "";
        }
    }

    int hashFunction(int id) {
        return id % SIZE;
    }

    void insert(int id, string title, string author) {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++) {
            int newIndex = (index + i) % SIZE;

            if (bookID[newIndex] == -1) {
                bookID[newIndex] = id;
                bookTitle[newIndex] = title;
                authorName[newIndex] = author;
                cout << "Book " << title << " inserted at Index " << newIndex << endl;
                return;
            } else {
                cout << "Collision at Index " << newIndex << endl;
            }
        }

        cout << "Hash Table is Full!" << endl;
    }

    void display() {
        cout << "\n========== LIBRARY BOOK RECORDS ==========" << endl;
        cout << "Index\tBook ID\tBook Title\t\tAuthor Name" << endl;

        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (bookID[i] == -1) {
                cout << "Empty" << endl;
            } else {
                cout << bookID[i] << "\t" << bookTitle[i] << "\t\t" << authorName[i] << endl;
            }
        }
    }
};

int main() {
    HashTable library;

    library.insert(301, "Data Structures", "Mark Allen");
    library.insert(311, "C++ Programming", "Bjarne");
    library.insert(321, "Database Systems", "Elmasri");
    library.insert(305, "Computer Networks", "Tanenbaum");
    library.insert(315, "Operating Systems", "Galvin");
    library.insert(308, "Artificial Intelligence", "Russell");

    library.display();

    return 0;
}
