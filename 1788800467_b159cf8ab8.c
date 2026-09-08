#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Function to find the maximum number in an array
int findMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    Singleton* singleton = getInstance();
    int numbers[] = {3, 5, 1, 8, 2, 9, 4};
    int n = sizeof(numbers) / sizeof(numbers[0]);
    int max = findMax(numbers, n);
    printf("Singleton Value: %d\n", singleton->value);
    printf("Max Number: %d\n", max);
    return 0;
}