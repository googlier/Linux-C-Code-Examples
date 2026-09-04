#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Problem: Generate and print a list of random numbers and find the maximum

int main() {
    srand(time(NULL));
    int n = 10; // Number of random numbers
    int arr[n];
    int max = arr[0];

    for (int i = 0; i < n; i++) {
        arr[i] = getInstance()->value;
        printf("%d ", arr[i]);
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    printf("\nMaximum: %d\n", max);

    return 0;
}