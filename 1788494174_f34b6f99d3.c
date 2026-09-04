#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
        }
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance

int main() {
    srand(time(NULL));

    // Get the singleton instance and print the data
    Singleton* singleton = getInstance();
    printf("Random number stored in Singleton: %d\n", singleton->data);

    // Destroy the singleton instance
    destroyInstance();

    return 0;
}