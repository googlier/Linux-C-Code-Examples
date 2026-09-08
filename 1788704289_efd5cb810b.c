#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void destroyInstance() {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0));

    // Create array of random numbers
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Singleton instance to store the maximum value
    Singleton* maxInstance = getInstance();

    // Find maximum value in array using Singleton
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] > maxInstance->data) {
            maxInstance->data = array[i];
        }
    }

    printf("Maximum value in array: %d\n", maxInstance->data);

    // Clean up
    destroyInstance();

    return 0;
}