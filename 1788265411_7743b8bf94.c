#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100
typedef struct {
    int data[MAX_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.size == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = MAX_SIZE;
    }
    return &instance;
}

// Problem: Find the maximum number in a singleton instance

int findMax() {
    Singleton* instance = getInstance();
    int max = instance->data[0];
    for (int i = 1; i < instance->size; i++) {
        if (instance->data[i] > max) {
            max = instance->data[i];
        }
    }
    return max;
}

int main() {
    printf("Maximum number: %d\n", findMax());
    return 0;
}