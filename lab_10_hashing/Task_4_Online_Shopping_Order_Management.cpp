#include <iostream>
#include <string>
using namespace std;

class HashTable {
private:
    static const int SIZE = 10;
    int orderID[SIZE];
    string customerName[SIZE];
    string productName[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            orderID[i] = -1;
            customerName[i] = "";
            productName[i] = "";
        }
    }

    int hashFunction(int id) {
        return id % SIZE;
    }

    void insert(int id, string customer, string product) {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++) {
            int newIndex = (index + i) % SIZE;

            if (orderID[newIndex] == -1) {
                orderID[newIndex] = id;
                customerName[newIndex] = customer;
                productName[newIndex] = product;
                cout << "Order " << id << " inserted at Index " << newIndex << endl;
                return;
            } else {
                cout << "Collision at Index " << newIndex << endl;
            }
        }

        cout << "Hash Table is Full!" << endl;
    }

    void display() {
        cout << "\n========== ONLINE SHOPPING ORDERS ==========" << endl;
        cout << "Index\tOrder ID\tCustomer\tProduct" << endl;

        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (orderID[i] == -1) {
                cout << "Empty" << endl;
            } else {
                cout << orderID[i] << "\t\t" << customerName[i] << "\t\t" << productName[i] << endl;
            }
        }
    }
};

int main() {
    HashTable shop;

    shop.insert(501, "Ali", "Laptop");
    shop.insert(511, "Ahmed", "Mobile");
    shop.insert(521, "Sara", "Headphones");
    shop.insert(506, "Bilal", "Keyboard");
    shop.insert(516, "Ayesha", "Mouse");
    shop.insert(526, "Hassan", "Monitor");
    shop.insert(508, "Fatima", "Printer");
    shop.insert(518, "Usman", "Tablet");

    shop.display();

    return 0;
}
