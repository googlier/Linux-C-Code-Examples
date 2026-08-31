#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_SIZE; ++i) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

// Problem: Implement a function that finds the maximum value in the data held by the Singleton instance

int findMax() {
    DataHolder* holder = getInstance();
    int max = holder->data[0];
    for (int i = 1; i < holder->count; ++i) {
        if (holder->data[i] > max) {
            max = holder->data[i];
        }
    }
    return max;
}

int main() {
    int max = findMax();
    printf("Max value: %d\n", max);
    return 0;
}