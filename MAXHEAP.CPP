#include <iostream>
using namespace std;

#define MAX 100

int heap[MAX];
int size = 0;

// Function to insert element
void insert(int val) {
    size++;
    int i = size;

    // Insert at end
    heap[i] = val;

    // Heapify up
    while (i > 1 && heap[i / 2] < heap[i]) {
        swap(heap[i / 2], heap[i]);
        i = i / 2;
    }
}

// Function to delete root (max element)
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
        int largest = i;

        if (left <= size && heap[left] > heap[largest])
            largest = left;

        if (right <= size && heap[right] > heap[largest])
            largest = right;

        if (largest != i) {
            swap(heap[i], heap[largest]);
            i = largest;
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
    insert(10);
    insert(20);
    insert(15);
    insert(30);
    insert(40);

    cout << "Max Heap: ";
    display();

    deleteRoot();

    cout << "After deletion: ";
    display();

    return 0;
}