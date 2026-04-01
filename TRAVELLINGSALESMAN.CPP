#include <iostream>
#include <climits>
using namespace std;

#define V 4   // number of cities

// Distance matrix
int dist[V][V] = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};

int dp[1 << V][V];

// Function to solve TSP
int tsp(int mask, int pos) {
    // If all cities visited, return to start
    if (mask == (1 << V) - 1)
        return dist[pos][0];

    if (dp[mask][pos] != -1)
        return dp[mask][pos];

    int ans = INT_MAX;

    // Try visiting unvisited cities
    for (int city = 0; city < V; city++) {
        if ((mask & (1 << city)) == 0) {
            int newAns = dist[pos][city] +
                         tsp(mask | (1 << city), city);
            ans = min(ans, newAns);
        }
    }

    return dp[mask][pos] = ans;
}

int main() {
    // Initialize dp array
    for (int i = 0; i < (1 << V); i++)
        for (int j = 0; j < V; j++)
            dp[i][j] = -1;

    cout << "Minimum travelling cost = " << tsp(1, 0);

    return 0;
}