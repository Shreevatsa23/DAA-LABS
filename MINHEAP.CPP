#include <iostream>
using namespace std;

#define MAX 100

int heap[MAX];
int size = 0;

// Function to insert element
void insert(int val) {
    size++;
    int i = size;

    heap[i] = val;

    // Heapify up (for Min Heap)
    while (i > 1 && heap[i / 2] > heap[i]) {
        swap(heap[i / 2], heap[i]);
        i = i / 2;
    }
}

// Function to delete root (minimum element)
void deleteRoot() {
    if (size == 0) {
        cout << "Heap is empty\n";
        return;
    }

    cout << "Deleted element: " << heap[1] << endl;

    // Replace root with last element
    heap[1] = heap[size];
    size--;

    // Heapify down
    int i = 1;
    while (2 * i <= size) {
        int left = 2 * i;
        int right = 2 * i + 1;
        int smallest = i;

        if (left <= size && heap[left] < heap[smallest])
            smallest = left;

        if (right <= size && heap[right] < heap[smallest])
            smallest = right;

        if (smallest != i) {
            swap(heap[i], heap[smallest]);
            i = smallest;
        } else
            break;
    }
}

// Function to display heap
void display() {
    for (int i = 1; i <= size; i++)
        cout << heap[i] << " ";
    cout << endl;
}

// Main function
int main() {
    insert(40);
    insert(20);
    insert(30);
    insert(10);
    insert(15);

    cout << "Min Heap: ";
    display();

    deleteRoot();

    cout << "After deletion: ";
    display();

    return 0;
}