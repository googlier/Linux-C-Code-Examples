#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % ARRAY_SIZE;
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int array[ARRAY_SIZE];

    // Initialize array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Find and print the value in the array that matches the singleton value
    int found = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] == singleton->value) {
            printf("Value %d found at index %d\n", singleton->value, i);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Value %d not found in array\n", singleton->value);
    }

    return 0;
}