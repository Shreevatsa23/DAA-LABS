#include <iostream>
using namespace std;

struct Node {
    int data[2];        // max 2 keys
    Node* child[3];     // max 3 children
    int count;          // number of keys

    Node(int val) {
        data[0] = val;
        count = 1;
        for (int i = 0; i < 3; i++)
            child[i] = NULL;
    }
};

// Function to print tree (inorder style)
void display(Node* root) {
    if (root == NULL) return;

    if (root->count == 1) {
        display(root->child[0]);
        cout << root->data[0] << " ";
        display(root->child[1]);
    } else {
        display(root->child[0]);
        cout << root->data[0] << " ";
        display(root->child[1]);
        cout << root->data[1] << " ";
        display(root->child[2]);
    }
}

// Simple insert (without full balancing logic)
Node* insert(Node* root, int key) {
    if (root == NULL)
        return new Node(key);

    // If leaf and space available
    if (root->child[0] == NULL) {
        if (root->count == 1) {
            if (key < root->data[0]) {
                root->data[1] = root->data[0];
                root->data[0] = key;
            } else {
                root->data[1] = key;
            }
            root->count = 2;
        } else {
            cout << "Node full! Splitting not implemented in this simple version.\n";
        }
        return root;
    }

    // Traverse to correct child
    if (key < root->data[0])
        root->child[0] = insert(root->child[0], key);
    else if (root->count == 1 || key < root->data[1])
        root->child[1] = insert(root->child[1], key);
    else
        root->child[2] = insert(root->child[2], key);

    return root;
}

// Main function
int main() {
    Node* root = NULL;

    root = insert(root, 10);
    insert(root, 20);
    insert(root, 5);

    cout << "2-3 Tree (Inorder): ";
    display(root);

    return 0;
}