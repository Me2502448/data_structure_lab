
#include <iostream>
#include <string>
using namespace std;


class Node {
public:
    string name;     
    Node* left;      
    Node* right;     

    Node(string n) {
        name = n;
        left = NULL;
        right = NULL;
    }
};


void showMember(Node* node) {
    cout << node->name << endl;


    if (node->left != NULL)
        cout << "   Left child  : " << node->left->name << endl;
    else
        cout << "   Left child  : None" << endl;

    if (node->right != NULL)
        cout << "   Right child : " << node->right->name << endl;
    else
        cout << "   Right child : None" << endl;
}

void displayTree(Node* node) {
    if (node == NULL)        // nothing to show, stop
        return;
    showMember(node);
    displayTree(node->left);
    displayTree(node->right);
}

int main() {
    
    Node* hod    = new Node("Dr. imran");
    Node* coord1 = new Node("Dr. Sara (Coordinator 1)");
    Node* coord2 = new Node("Dr. Bilal (Coordinator 2)");
    Node* fac1   = new Node("Mr. Ali (Faculty)");
    Node* fac2   = new Node("Ms. Hina (Faculty)");
    Node* fac3   = new Node("Mr. Usman (Faculty)");
    Node* fac4   = new Node("Ms. Zara (Faculty)");

    
    hod->left = coord1;
    hod->right = coord2;

    coord1->left = fac1;
    coord1->right = fac2;

    coord2->left = fac3;
    coord2->right = fac4;

    
    cout << "University Department Hierarchy" << endl;
    cout << endl;
    displayTree(hod);

    return 0;
}
