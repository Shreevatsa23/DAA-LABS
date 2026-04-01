#include <iostream>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node *left, *right, *parent;

    Node(int val) {
        data = val;
        color = RED;
        left = right = parent = NULL;
    }
};

class RBTree {
private:
    Node* root;

    // Left Rotation
    void rotateLeft(Node* &root, Node* &pt) {
        Node* right_child = pt->right;
        pt->right = right_child->left;

        if (pt->right != NULL)
            pt->right->parent = pt;

        right_child->parent = pt->parent;

        if (pt->parent == NULL)
            root = right_child;
        else if (pt == pt->parent->left)
            pt->parent->left = right_child;
        else
            pt->parent->right = right_child;

        right_child->left = pt;
        pt->parent = right_child;
    }

    // Right Rotation
    void rotateRight(Node* &root, Node* &pt) {
        Node* left_child = pt->left;
        pt->left = left_child->right;

        if (pt->left != NULL)
            pt->left->parent = pt;

        left_child->parent = pt->parent;

        if (pt->parent == NULL)
            root = left_child;
        else if (pt == pt->parent->left)
            pt->parent->left = left_child;
        else
            pt->parent->right = left_child;

        left_child->right = pt;
        pt->parent = left_child;
    }

    // Fix violations after insertion
    void fixInsert(Node* &root, Node* &pt) {
        Node* parent_pt = NULL;
        Node* grand_parent_pt = NULL;

        while ((pt != root) && (pt->color != BLACK) &&
               (pt->parent->color == RED)) {

            parent_pt = pt->parent;
            grand_parent_pt = pt->parent->parent;

            // Parent is left child
            if (parent_pt == grand_parent_pt->left) {
                Node* uncle_pt = grand_parent_pt->right;

                // Case 1: Uncle is RED
                if (uncle_pt != NULL && uncle_pt->color == RED) {
                    grand_parent_pt->color = RED;
                    parent_pt->color = BLACK;
                    uncle_pt->color = BLACK;
                    pt = grand_parent_pt;
                }
                else {
                    // Case 2: pt is right child
                    if (pt == parent_pt->right) {
                        rotateLeft(root, parent_pt);
                        pt = parent_pt;
                        parent_pt = pt->parent;
                    }

                    // Case 3: pt is left child
                    rotateRight(root, grand_parent_pt);
                    swap(parent_pt->color, grand_parent_pt->color);
                    pt = parent_pt;
                }
            }
            else {
                Node* uncle_pt = grand_parent_pt->left;

                if ((uncle_pt != NULL) && (uncle_pt->color == RED)) {
                    grand_parent_pt->color = RED;
                    parent_pt->color = BLACK;
                    uncle_pt->color = BLACK;
                    pt = grand_parent_pt;
                }
                else {
                    if (pt == parent_pt->left) {
                        rotateRight(root, parent_pt);
                        pt = parent_pt;
                        parent_pt = pt->parent;
                    }

                    rotateLeft(root, grand_parent_pt);
                    swap(parent_pt->color, grand_parent_pt->color);
                    pt = parent_pt;
                }
            }
        }
        root->color = BLACK;
    }

    // BST insert
    Node* BSTinsert(Node* root, Node* pt) {
        if (root == NULL)
            return pt;

        if (pt->data < root->data) {
            root->left = BSTinsert(root->left, pt);
            root->left->parent = root;
        }
        else if (pt->data > root->data) {
            root->right = BSTinsert(root->right, pt);
            root->right->parent = root;
        }

        return root;
    }

    // Inorder traversal
    void inorderHelper(Node* root) {
        if (root == NULL)
            return;

        inorderHelper(root->left);
        cout << root->data << " ";
        inorderHelper(root->right);
    }

public:
    RBTree() { root = NULL; }

    void insert(int data) {
        Node* pt = new Node(data);
        root = BSTinsert(root, pt);
        fixInsert(root, pt);
    }

    void inorder() {
        inorderHelper(root);
    }
};

// Main function
int main() {
    RBTree tree;

    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(15);
    tree.insert(25);

    cout << "Inorder traversal: ";
    tree.inorder();

    return 0;
}