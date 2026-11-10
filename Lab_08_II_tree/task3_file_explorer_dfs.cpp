
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string folder;      // folder name
    Node* left;
    Node* right;

    Node(string f) {
        folder = f;
        left = NULL;
        right = NULL;
    }
};


void inorder(Node* node) {
    if (node == NULL)
        return;
    inorder(node->left);                
    cout << node->folder << "  ";       
    inorder(node->right);               
}


void preorder(Node* node) {
    if (node == NULL)
        return;
    cout << node->folder << "  ";      
    preorder(node->left);
    preorder(node->right);
}

void postorder(Node* node) {
    if (node == NULL)
        return;
    postorder(node->left);
    postorder(node->right);
    cout << node->folder << "  ";       
}

int main() {
    /*
       Build the tree
                       C Drive
                     /         \
                Documents     Pictures
                 /     \        /     \
              Work    Study  Family   Trips
    */
    Node* root = new Node("C Drive");
    root->left = new Node("Documents");
    root->right = new Node("Pictures");

    root->left->left = new Node("Work");
    root->left->right = new Node("Study");

    root->right->left = new Node("Family");
    root->right->right = new Node("Trips");

    cout << "In-order   (Left, Root, Right):" << endl;
    inorder(root);
    cout << endl << endl;

    cout << "Pre-order  (Root, Left, Right):" << endl;
    preorder(root);
    cout << endl << endl;

    cout << "Post-order (Left, Right, Root):" << endl;
    postorder(root);
    cout << endl;

    return 0;
}
