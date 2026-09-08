#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.instance) {
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));

    // Create an array of random integers
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Singleton instance
    Singleton* singleton = getInstance();
    singleton->data = array[0];

    // Print the array and the singleton data
    printf("Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\nSingleton Data: %d\n", singleton->data);

    return 0;
}