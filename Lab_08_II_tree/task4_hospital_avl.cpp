
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int token;          // appointment token number
    Node* left;
    Node* right;
    int height;

    Node(int t) {
        token = t;
        left = NULL;
        right = NULL;
        height = 1;     // a new node is a leaf, so height = 1
    }
};

// Return the larger of two numbers
int maxOf(int a, int b) {
    if (a > b)
        return a;
    return b;
}

// Height of a node (an empty node has height 0)
int getHeight(Node* node) {
    if (node == NULL)
        return 0;
    return node->height;
}

// Balance factor = left height - right height
int getBalance(Node* node) {
    if (node == NULL)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Recalculate the height of a node from its children
void updateHeight(Node* node) {
    node->height = 1 + maxOf(getHeight(node->left), getHeight(node->right));
}

/*
   Right rotation (used when the LEFT side is too heavy)
         y                x
        /                / \
       x       --->     a   y
      / \                  /
     a   b                b
*/
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* b = x->right;

    x->right = y;       // y goes down to the right of x
    y->left = b;        // b becomes the left child of y

    updateHeight(y);    // y is lower now, so update it first
    updateHeight(x);
    return x;           // x is the new root of this part
}

/*
   Left rotation (used when the RIGHT side is too heavy)
       x                    y
        \                  / \
         y       --->     x   b
        / \                \
       a   b                a
*/
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* a = y->left;

    y->left = x;        // x goes down to the left of y
    x->right = a;       // a becomes the right child of x

    updateHeight(x);
    updateHeight(y);
    return y;
}

// Insert a token (normal BST rule) and then balance the tree
Node* insert(Node* node, int token) {
    // 1) BST insertion: smaller goes left, bigger goes right
    if (node == NULL)
        return new Node(token);
    if (token < node->token)
        node->left = insert(node->left, token);
    else if (token > node->token)
        node->right = insert(node->right, token);
    else
        return node;    // duplicate tokens are not allowed

    // 2) update height of this node
    updateHeight(node);

    // 3) check the balance factor
    int balance = getBalance(node);

    // LL case: left side heavy, new token went to left-left
    if (balance > 1 && token < node->left->token)
        return rightRotate(node);

    // RR case: right side heavy, new token went to right-right
    if (balance < -1 && token > node->right->token)
        return leftRotate(node);

    // LR case: left side heavy, new token went to left-right
    // first rotate the left child to the left, then rotate right
    if (balance > 1 && token > node->left->token) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL case: right side heavy, new token went to right-left
    // first rotate the right child to the right, then rotate left
    if (balance < -1 && token < node->right->token) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;        // already balanced
}

// In-order traversal (gives tokens in sorted order)
void inorder(Node* node) {
    if (node == NULL)
        return;
    inorder(node->left);
    cout << node->token << "  ";
    inorder(node->right);
}

// Print every node with its height and balance factor
void showDetails(Node* node) {
    if (node == NULL)
        return;
    showDetails(node->left);
    cout << "Token " << node->token
         << " | Height: " << node->height
         << " | Balance factor: " << getBalance(node) << endl;
    showDetails(node->right);
}

// Draw the tree sideways (right child on top, left child at the bottom)
void printTree(Node* node, int level) {
    if (node == NULL)
        return;
    printTree(node->right, level + 1);
    cout << string(level * 6, ' ') << node->token << endl;
    printTree(node->left, level + 1);
}

int main() {
    Node* root = NULL;
    int tokens[] = {15, 25, 35, 45, 55, 65, 75};

    // Insert all the tokens one by one
    for (int i = 0; i < 7; i++) {
        root = insert(root, tokens[i]);
        cout << "Inserted " << tokens[i] << " -> root is now " << root->token << endl;
    }

    cout << endl << "In-order traversal (sorted tokens):" << endl;
    inorder(root);

    cout << endl << endl << "Height and balance factor of each node:" << endl;
    showDetails(root);

    cout << endl << "Final balanced tree structure (root on the left):" << endl;
    printTree(root, 0);

    return 0;
}
