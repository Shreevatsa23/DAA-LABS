#include <iostream>
using namespace std;

// Function to find safe position
int josephus(int n, int k) {
    if (n == 1)
        return 0;

    return (josephus(n - 1, k) + k) % n;
}

int main() {
    int n = 7; // number of people
    int k = 3; // step count

    // +1 because index starts from 0
    cout << "Safe position = " << josephus(n, k) + 1;

    return 0;
}