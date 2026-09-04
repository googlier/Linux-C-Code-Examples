#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_CONNECTIONS 10
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool *getConnectionPool() {
    static ConnectionPool pool;
    static int initialized = 0;
    if (!initialized) {
        pool.count = 0;
        initialized = 1;
    }
    return &pool;
}

int getNewConnection() {
    ConnectionPool *pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++] = rand() % 100;
    }
    return -1;
}

// Problem: Implement a function to find the maximum and minimum elements in an array using a divide and conquer approach.

void findMaxMin(int arr[], int low, int high, int *max, int *min) {
    int mid, max1, min1;
    if (low == high) {
        *max = *min = arr[low];
        return;
    }
    if (high == low + 1) {
        if (arr[low] > arr[high]) {
            *max = arr[low];
            *min = arr[high];
        } else {
            *max = arr[high];
            *min = arr[low];
        }
        return;
    }
    mid = (low + high) / 2;
    findMaxMin(arr, low, mid, &max1, &min1);
    findMaxMin(arr, mid + 1, high, &max, &min);
    if (max1 > *max) *max = max1;
    if (min1 < *min) *min = min1;
}

int main() {
    srand(time(0));
    int n = 10, arr[n];
    for (int i = 0; i < n; i++) {
        arr[i] = getNewConnection();
    }
    int max, min;
    findMaxMin(arr, 0, n - 1, &max, &min);
    printf("Max: %d, Min: %d\n", max, min);
    return 0;
}