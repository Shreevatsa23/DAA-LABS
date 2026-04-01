#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// Node structure
struct Node {
    char data;
    int freq;
    Node *left, *right;

    Node(char d, int f) {
        data = d;
        freq = f;
        left = right = NULL;
    }
};

// Comparator for priority queue (min heap)
struct compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Function to print Huffman codes
void printCodes(Node* root, string str) {
    if (!root)
        return;

    // If leaf node
    if (root->data != '$')
        cout << root->data << ": " << str << endl;

    printCodes(root->left, str + "0");
    printCodes(root->right, str + "1");
}

int main() {
    char arr[] = {'A', 'B', 'C', 'D'};
    int freq[] = {5, 9, 12, 13};
    int n = 4;

    priority_queue<Node*, vector<Node*>, compare> pq;

    // Create leaf nodes and push into queue
    for (int i = 0; i < n; i++) {
        pq.push(new Node(arr[i], freq[i]));
    }

    // Build Huffman Tree
    while (pq.size() != 1) {
        Node *left = pq.top(); pq.pop();
        Node *right = pq.top(); pq.pop();

        Node *newNode = new Node('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        pq.push(newNode);
    }

    // Print Huffman Codes
    printCodes(pq.top(), "");

    return 0;
}