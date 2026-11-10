
#include <iostream>
#include <string>
#include <queue>        // for queue
using namespace std;

class Node {
public:
    string category;    // product category name
    Node* left;
    Node* right;

    Node(string c) {
        category = c;
        left = NULL;
        right = NULL;
    }
};


void bfs(Node* root) {
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);               // start with the root in the queue

    while (!q.empty()) {        // repeat until the queue is empty
        Node* current = q.front();  // look at the FIRST node in the queue
        q.pop();                    // remove it from the queue
        cout << current->category << "  ";

        if (current->left != NULL)
            q.push(current->left);
        if (current->right != NULL)
            q.push(current->right);
    }
    cout << endl;
}

int main() {
    /*
       Build the tree
                       Shopping
                     /          \
              Electronics      Clothing
               /      \         /     \
           Mobiles  Laptops   Men    Women
                                       \
                                   Accessories
    */
    Node* root = new Node("Shopping");
    root->left = new Node("Electronics");
    root->right = new Node("Clothing");

    root->left->left = new Node("Mobiles");
    root->left->right = new Node("Laptops");

    root->right->left = new Node("Men");
    root->right->right = new Node("Women");

    root->right->right->right = new Node("Accessories");

    cout << "Product categories in BFS order (level by level):" << endl;
    bfs(root);

    return 0;
}
