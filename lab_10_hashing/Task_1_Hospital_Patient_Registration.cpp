#include <iostream>
#include <string>
using namespace std;

class HashTable {
private:
    static const int SIZE = 10;
    int patientID[SIZE];
    string patientName[SIZE];
    string disease[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            patientID[i] = -1;
            patientName[i] = "";
            disease[i] = "";
        }
    }

    int hashFunction(int id) {
        return id % SIZE;
    }

    void insert(int id, string name, string dis) {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++) {
            int newIndex = (index + i) % SIZE;

            if (patientID[newIndex] == -1) {
                patientID[newIndex] = id;
                patientName[newIndex] = name;
                disease[newIndex] = dis;
                cout << "Patient " << name << " inserted at Index " << newIndex << endl;
                return;
            } else {
                cout << "Collision at Index " << newIndex << endl;
            }
        }

        cout << "Hash Table is Full!" << endl;
    }

    void display() {
        cout << "\n========== PATIENT RECORDS ==========" << endl;
        cout << "Index\tPatient ID\tName\tDisease" << endl;

        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (patientID[i] == -1) {
                cout << "Empty" << endl;
            } else {
                cout << patientID[i] << "\t\t" << patientName[i] << "\t" << disease[i] << endl;
            }
        }
    }
};

int main() {
    HashTable hospital;

    hospital.insert(201, "Ahmed", "Fever");
    hospital.insert(211, "Sara", "Flu");
    hospital.insert(221, "Ali", "Diabetes");
    hospital.insert(205, "Hassan", "Allergy");
    hospital.insert(215, "Ayesha", "Asthma");
    hospital.insert(208, "Bilal", "Fever");

    hospital.display();

    return 0;
}
