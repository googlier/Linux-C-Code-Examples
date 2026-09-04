#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Global instance
Singleton* instance = NULL;

// Function to get the singleton instance
Singleton* getSingletonInstance(int newData) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
    }
    return instance;
}

// Function to free the singleton instance
void freeSingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    // Create and use the singleton instance
    Singleton* singleton = getSingletonInstance(rand() % 100);
    printf("Singleton Data: %d\n", singleton->data);

    // Free the singleton instance
    freeSingletonInstance();

    return 0;
}