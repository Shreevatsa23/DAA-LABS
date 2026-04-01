#include <iostream>
#include <queue>
using namespace std;

// Node structure
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

// Insert (Level Order)
Node* insert(Node* root, int key) {
    if (root == NULL)
        return new Node(key);

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        if (temp->left == NULL) {
            temp->left = new Node(key);
            return root;
        } else {
            q.push(temp->left);
        }

        if (temp->right == NULL) {
            temp->right = new Node(key);
            return root;
        } else {
            q.push(temp->right);
        }
    }
    return root;
}

// Find deepest node
Node* getDeepest(Node* root) {
    queue<Node*> q;
    q.push(root);
    Node* temp;

    while (!q.empty()) {
        temp = q.front();
        q.pop();

        if (temp->left)
            q.push(temp->left);
        if (temp->right)
            q.push(temp->right);
    }
    return temp;
}

// Delete deepest node
void deleteDeepest(Node* root, Node* d_node) {
    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        if (temp->left) {
            if (temp->left == d_node) {
                temp->left = NULL;
                delete d_node;
                return;
            } else {
                q.push(temp->left);
            }
        }

        if (temp->right) {
            if (temp->right == d_node) {
                temp->right = NULL;
                delete d_node;
                return;
            } else {
                q.push(temp->right);
            }
        }
    }
}

// Delete a node
Node* deleteNode(Node* root, int key) {
    if (root == NULL)
        return NULL;

    if (root->left == NULL && root->right == NULL) {
        if (root->data == key)
            return NULL;
        else
            return root;
    }

    queue<Node*> q;
    q.push(root);

    Node* key_node = NULL;
    Node* temp;

    while (!q.empty()) {
        temp = q.front();
        q.pop();

        if (temp->data == key)
            key_node = temp;

        if (temp->left)
            q.push(temp->left);
        if (temp->right)
            q.push(temp->right);
    }

    if (key_node != NULL) {
        Node* deepest = getDeepest(root);
        int x = deepest->data;
        deleteDeepest(root, deepest);
        key_node->data = x;
    }

    return root;
}

// Inorder traversal
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Main function
int main() {
    Node* root = NULL;

    root = insert(root, 10);
    insert(root, 20);
    insert(root, 30);
    insert(root, 40);
    insert(root, 50);

    cout << "Inorder before deletion: ";
    inorder(root);

    root = deleteNode(root, 20);

    cout << "\nInorder after deletion: ";
    inorder(root);

    return 0;
}